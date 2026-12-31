"""Pluggable vintage Win32 compiler runner (native on Windows, Wine on Linux)."""

from __future__ import annotations

import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from typing import Sequence

COMPILERS: dict[str, dict[str, str]] = {
    "msvc4": {
        "env": "HEXPLORE_MSVC4_ROOT",
        "bin": "MSDEV/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ 4.x (4.0/4.1/4.2)",
    },
    "msvc5": {
        "env": "HEXPLORE_MSVC5_ROOT",
        "bin": "VC/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ 5.0",
    },
    "msvc6": {
        "env": "HEXPLORE_MSVC6_ROOT",
        "bin": "VC98/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ 6.0",
    },
    "msvc71": {
        "env": "HEXPLORE_MSVC71_ROOT",
        "bin": "Vc7/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ .NET 2003 (7.1)",
    },
    "msvc8": {
        "env": "HEXPLORE_MSVC8_ROOT",
        "bin": "VC/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ 2005 (8.0)",
    },
    "msvc9": {
        "env": "HEXPLORE_MSVC9_ROOT",
        "bin": "VC/bin",
        "default_tool": "cl.exe",
        "description": "Microsoft Visual C++ 2008 (9.0)",
    },
    "watcom": {
        "env": "HEXPLORE_WATCOM_ROOT",
        "bin": "binnt",
        "default_tool": "wcl386.exe",
        "description": "Open Watcom / Watcom C/C++",
    },
}

TOOL_NAMES = ("cl", "link", "dumpbin", "undname", "wcc386", "wcl386", "wlink")

_PATH_FLAG_PREFIXES = (
    "/I",
    "/Fo",
    "/Fe",
    "/OUT:",
    "/LIBPATH:",
    "-i=",
    "-fo=",
)

_FALLBACK_BIN_DIRS = {
    "msvc4": ("MSDEV/bin", "VC/bin", "bin"),
    "msvc5": ("VC/bin", "bin"),
    "msvc6": ("VC98/bin", "VC/bin", "bin"),
    "msvc71": ("Vc7/bin", "VC/bin", "bin"),
    "msvc8": ("VC/bin",),
    "msvc9": ("VC/bin",),
    "watcom": ("binnt",),
}


def _resolve_ci(base: Path, rel: str) -> Path | None:
    """Resolve a relative POSIX path under ``base`` case-insensitively."""
    cur = base
    for part in Path(rel).parts:
        if not cur.is_dir():
            return None
        direct = cur / part
        if direct.exists():
            cur = direct
            continue
        target = part.lower()
        match = None
        for entry in cur.iterdir():
            if entry.name.lower() == target:
                match = entry
                break
        if match is None:
            return None
        cur = match
    return cur


def _find_tool_exe(root: Path, compiler: str, tool_exe: str) -> Path | None:
    """Locate ``tool_exe`` under ``root`` checking canonical compiler bin subdirs case-insensitively."""
    candidates = _FALLBACK_BIN_DIRS.get(compiler, (COMPILERS[compiler]["bin"],))
    for sub in candidates:
        path = _resolve_ci(root, f"{sub}/{tool_exe}")
        if path is not None and path.is_file():
            return path
    return None


def _compiler_env_dirs(root: Path, compiler: str, exe_path: Path) -> tuple[list[Path], list[Path], list[Path]]:
    """Return ``(bin_dirs, include_dirs, lib_dirs)`` for ``exe_path`` under ``root``."""
    bin_dirs: list[Path] = [exe_path.parent]
    include_dirs: list[Path] = []
    lib_dirs: list[Path] = []

    toolchain_base = exe_path.parent.parent
    candidates_inc = ("include", "mfc/include", "atlmfc/include")
    candidates_lib = ("lib", "mfc/lib", "atlmfc/lib")
    for base in (toolchain_base, root):
        for rel in candidates_inc:
            d = _resolve_ci(base, rel)
            if d is not None and d.is_dir() and d not in include_dirs:
                include_dirs.append(d)
        for rel in candidates_lib:
            d = _resolve_ci(base, rel)
            if d is not None and d.is_dir() and d not in lib_dirs:
                lib_dirs.append(d)
    if compiler == "watcom":
        d = _resolve_ci(root, "h")
        if d is not None and d.is_dir() and d not in include_dirs:
            include_dirs.append(d)
        d = _resolve_ci(root, "lib386")
        if d is not None and d.is_dir() and d not in lib_dirs:
            lib_dirs.append(d)
    return bin_dirs, include_dirs, lib_dirs


def compiler_root(name: str = "msvc4") -> Path:
    """Resolve and validate the installation root directory for ``name``."""
    if name not in COMPILERS:
        raise ValueError(f"Unknown compiler {name!r}; expected one of {sorted(COMPILERS)}")
    meta = COMPILERS[name]
    raw_root = os.environ.get(meta["env"]) or os.environ.get("HEXPLORE_COMPILER_ROOT")
    if not raw_root:
        raise RuntimeError(
            f"Compiler root not configured: set {meta['env']} or HEXPLORE_COMPILER_ROOT"
        )
    root = Path(raw_root)
    if _find_tool_exe(root, name, meta["default_tool"]) is None:
        raise FileNotFoundError(
            f"Expected {meta['default_tool']} under {root / meta['bin']}"
        )
    return root


def windows_path(path: str | os.PathLike[str]) -> str:
    """Convert a POSIX path such as ``/a/b/c`` into a Wine Windows path ``Z:\\a\\b\\c``."""
    text = os.fspath(path)
    if len(text) >= 2 and text[1] == ":" and text[0].isalpha():
        return text.replace("/", "\\")
    converted = text.replace("/", "\\")
    if converted.startswith("\\"):
        return f"Z:{converted}"
    return converted


def _convert_arg(arg: str) -> str:
    """Convert path-bearing compiler flags and existing absolute paths for Wine."""
    for prefix in _PATH_FLAG_PREFIXES:
        if arg.startswith(prefix) and len(arg) > len(prefix):
            val = arg[len(prefix) :]
            if val.startswith("/"):
                return prefix + windows_path(val)
            return arg
    if arg.startswith("/") and os.path.exists(arg):
        return windows_path(arg)
    return arg


def _start_wineserver(env: dict[str, str]) -> None:
    """Launch ``wineserver -p`` detached so Wine does not hold stdout/stderr pipes."""
    try:
        subprocess.Popen(
            ["wineserver", "-p"],
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
            start_new_session=True,
        )
    except FileNotFoundError:
        pass


def run(
    tool: str,
    compiler: str = "msvc4",
    arguments: Sequence[str] = (),
) -> int:
    """Run a vintage Win32 compiler/linker tool and stream combined output."""
    if tool not in TOOL_NAMES:
        raise ValueError(f"Unsupported tool {tool!r}; expected one of {TOOL_NAMES}")
    root = compiler_root(compiler)
    exe_name = tool if tool.lower().endswith(".exe") else f"{tool}.exe"
    exe_path = _find_tool_exe(root, compiler, exe_name)
    if exe_path is None:
        raise FileNotFoundError(
            f"Tool {exe_name} not found under {root / COMPILERS[compiler]['bin']}"
        )

    bin_dirs, include_dirs, lib_dirs = _compiler_env_dirs(root, compiler, exe_path)
    args = list(arguments)
    if os.name == "nt":
        cmd = [str(exe_path), *args]
        env = os.environ.copy()
        extra_path = ";".join(str(d) for d in bin_dirs)
        env["PATH"] = f"{extra_path};{env['PATH']}" if env.get("PATH") else extra_path
        if include_dirs:
            inc_val = ";".join(str(d) for d in include_dirs)
            env["INCLUDE"] = f"{inc_val};{env['INCLUDE']}" if env.get("INCLUDE") else inc_val
        if lib_dirs:
            lib_val = ";".join(str(d) for d in lib_dirs)
            env["LIB"] = f"{lib_val};{env['LIB']}" if env.get("LIB") else lib_val
    else:
        wineprefix = os.environ.get("HEXPLORE_WINEPREFIX")
        if not wineprefix:
            raise RuntimeError(
                "HEXPLORE_WINEPREFIX must be set when running vintage compilers via Wine"
            )
        env = os.environ.copy()
        env["WINEPREFIX"] = wineprefix
        env.setdefault("WINEDEBUG", "-all")
        win_bins = ";".join(windows_path(d) for d in bin_dirs)
        env["WINEPATH"] = f"{win_bins};{env['WINEPATH']}" if env.get("WINEPATH") else win_bins
        if include_dirs:
            win_incs = ";".join(windows_path(d) for d in include_dirs)
            env["INCLUDE"] = f"{win_incs};{env['INCLUDE']}" if env.get("INCLUDE") else win_incs
        if lib_dirs:
            win_libs = ";".join(windows_path(d) for d in lib_dirs)
            env["LIB"] = f"{win_libs};{env['LIB']}" if env.get("LIB") else win_libs
        _start_wineserver(env)

        converted: list[str] = []
        convert_next = False
        for arg in args:
            if convert_next:
                converted.append(windows_path(arg) if arg.startswith("/") else arg)
                convert_next = False
                continue
            if arg in ("/I", "/Fo", "/Fe"):
                converted.append(arg)
                convert_next = True
                continue
            converted.append(_convert_arg(arg))
        cmd = ["wine", str(exe_path), *converted]

    # Capture output via a temp file so detached Wine helpers (winedevice.exe)
    # cannot hold a pipe write-end open and deadlock subprocess.run().
    with tempfile.TemporaryFile() as out_f:
        proc = subprocess.run(
            cmd,
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=out_f,
            stderr=subprocess.STDOUT,
            close_fds=True,
        )
        out_f.seek(0)
        output = out_f.read()
    if output:
        sys.stdout.buffer.write(output)
        sys.stdout.buffer.flush()
    return proc.returncode


def _main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Run a vintage Win32 compiler tool.")
    parser.add_argument(
        "--compiler",
        default="msvc4",
        choices=sorted(COMPILERS),
        help="Compiler preset (default: msvc4)",
    )
    parser.add_argument(
        "--tool",
        default="cl",
        choices=TOOL_NAMES,
        help="Tool executable to run (default: cl)",
    )
    parser.add_argument(
        "arguments",
        nargs=argparse.REMAINDER,
        help="Arguments forwarded to the compiler tool",
    )
    args = parser.parse_args(argv)
    forwarded = list(args.arguments)
    if forwarded and forwarded[0] == "--":
        forwarded = forwarded[1:]
    return run(args.tool, args.compiler, forwarded)


if __name__ == "__main__":
    sys.exit(_main())
