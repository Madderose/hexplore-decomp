#!/usr/bin/env python3
"""Compare build plans and compiled COFF outputs across two git commits.

Modeled on momusdigital/fnv_decomp/tools/compare_builds.py.
Never requires hexplore.exe for CI plan/shard/report execution.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shlex
import shutil
import stat
import struct
import subprocess
import sys
import tempfile
from collections import deque
from pathlib import Path
from typing import Any

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.MULTILINE)
HSPACE_RE = re.compile(r"[ \t\f\v]+")
LINE_CONT_RE = re.compile(r"\\\r?\n")

UNTRUSTED_EXACT = {"build/units.json"}
UNTRUSTED_PREFIXES = ("src/", "include/")
TRUSTED_EXACT = {
    "LICENSE",
    "pyproject.toml",
    "uv.lock",
    ".gitignore",
    "build/standards.json",
    "build/function_index.json",
    "build/image_check.json",
    "build/symbols.json",
}
TRUSTED_PREFIXES = (".github/", "tools/", "tests/")
REGULAR_MODES = {"100644", "100755"}


def _norm_addr(addr: str) -> str:
    raw = str(addr).strip().lower()
    if raw.startswith("0x"):
        raw = raw[2:]
    return f"0x{int(raw, 16):08x}"


def code_only(text: str) -> str:
    """Strip C/C++ comments (preserving string/char literals), handle line
    continuations, collapse horizontal whitespace, and drop blank lines.
    """
    src = LINE_CONT_RE.sub("", text.replace("\r\n", "\n"))
    out: list[str] = []
    i = 0
    n = len(src)
    while i < n:
        ch = src[i]
        nxt = src[i + 1] if i + 1 < n else ""

        # String literal
        if ch == '"':
            start = i
            i += 1
            while i < n:
                if src[i] == "\\" and i + 1 < n:
                    i += 2
                    continue
                if src[i] == '"':
                    i += 1
                    break
                i += 1
            out.append(src[start:i])
            continue

        # Character literal
        if ch == "'":
            start = i
            i += 1
            while i < n:
                if src[i] == "\\" and i + 1 < n:
                    i += 2
                    continue
                if src[i] == "'":
                    i += 1
                    break
                i += 1
            out.append(src[start:i])
            continue

        # Single-line comment
        if ch == "/" and nxt == "/":
            i += 2
            while i < n and src[i] != "\n":
                i += 1
            continue

        # Block comment
        if ch == "/" and nxt == "*":
            i += 2
            while i < n:
                if src[i] == "*" and i + 1 < n and src[i + 1] == "/":
                    i += 2
                    break
                if src[i] == "\n":
                    out.append("\n")
                i += 1
            out.append(" ")
            continue

        out.append(ch)
        i += 1

    cleaned_lines: list[str] = []
    for line in "".join(out).split("\n"):
        collapsed = HSPACE_RE.sub(" ", line).strip()
        if collapsed:
            cleaned_lines.append(collapsed)
    return "\n".join(cleaned_lines)


def include_graph(root: Path, files: list[str] | set[str]) -> dict[str, set[str]]:
    """Map each file in `files` to the set of files in `files` it may #include
    using case-insensitive tail matching.
    """
    file_list = sorted({f.replace("\\", "/") for f in files})
    lowered = [(f, f.lower()) for f in file_list]
    graph: dict[str, set[str]] = {f: set() for f in file_list}

    for rel in file_list:
        full_path = root / rel
        if not full_path.is_file() or full_path.is_symlink():
            continue
        text = full_path.read_text(encoding="utf-8", errors="replace")
        graph[rel] = _match_includes(text, lowered)
    return graph


def _match_includes(text: str, lowered_files: list[tuple[str, str]]) -> set[str]:
    deps: set[str] = set()
    for inc in INCLUDE_RE.findall(text):
        inc_norm = inc.replace("\\", "/").lstrip("./").lower()
        tail = "/" + inc_norm
        for orig, low in lowered_files:
            if low == inc_norm or low.endswith(tail):
                deps.add(orig)
    return deps


def include_graph_from_texts(texts: dict[str, str]) -> dict[str, set[str]]:
    """In-memory variant of `include_graph` for git-object planning."""
    file_list = sorted({f.replace("\\", "/") for f in texts})
    lowered = [(f, f.lower()) for f in file_list]
    return {f: _match_includes(texts.get(f, ""), lowered) for f in file_list}


def transitive_includers(
    graph: dict[str, set[str]], changed: set[str]
) -> set[str]:
    """Return `changed` plus every file that transitively includes any file in `changed`."""
    reverse: dict[str, set[str]] = {f: set() for f in graph}
    for src, deps in graph.items():
        for dep in deps:
            reverse.setdefault(dep, set()).add(src)

    visited = set(changed)
    queue = deque(changed)
    while queue:
        cur = queue.popleft()
        for parent in reverse.get(cur, ()):
            if parent not in visited:
                visited.add(parent)
                queue.append(parent)
    return visited


def tree_files(root: Path) -> dict[str, str]:
    """Map relative POSIX path under `root` to SHA-256 hex digest, or
    `'not a regular file'` for symlinks and special files.
    """
    result: dict[str, str] = {}
    root = Path(root)
    for dirpath, dirnames, filenames in os.walk(root, followlinks=False):
        dir_p = Path(dirpath)
        keep_dirs: list[str] = []
        for d in sorted(dirnames):
            if d == ".git":
                continue
            dp = dir_p / d
            st = os.lstat(dp)
            if stat.S_ISLNK(st.st_mode):
                rel = dp.relative_to(root).as_posix()
                result[rel] = "not a regular file"
            else:
                keep_dirs.append(d)
        dirnames[:] = keep_dirs

        for fname in sorted(filenames):
            fp = dir_p / fname
            rel = fp.relative_to(root).as_posix()
            st = os.lstat(fp)
            if not stat.S_ISREG(st.st_mode):
                result[rel] = "not a regular file"
                continue
            h = hashlib.sha256()
            with open(fp, "rb") as f:
                for chunk in iter(lambda: f.read(65536), b""):
                    h.update(chunk)
            result[rel] = h.hexdigest()
    return result


def is_allowed_path(path: str, trusted: bool = False) -> bool:
    p = path.replace("\\", "/")
    if p in UNTRUSTED_EXACT or p.startswith(UNTRUSTED_PREFIXES):
        return True
    if p.lower().endswith(".md"):
        return True
    if trusted and (p in TRUSTED_EXACT or p.startswith(TRUSTED_PREFIXES)):
        return True
    return False


def _git(repo: Path, *args: str, check: bool = True) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run(
        ["git", "-C", str(repo), *args],
        capture_output=True,
        check=check,
    )


def _git_rev_parse(repo: Path, rev: str) -> str:
    return _git(repo, "rev-parse", rev).stdout.decode("utf-8").strip()


def _git_ls_tree(repo: Path, rev: str) -> dict[str, tuple[str, str]]:
    """Return {path: (mode, object_sha)} for all entries at `rev`."""
    proc = _git(repo, "ls-tree", "-r", "-z", rev)
    entries: dict[str, tuple[str, str]] = {}
    for raw in proc.stdout.split(b"\0"):
        if not raw:
            continue
        meta, path_b = raw.split(b"\t", 1)
        mode, _obj_type, sha = meta.decode("ascii").split(" ")
        entries[path_b.decode("utf-8", errors="surrogateescape")] = (mode, sha)
    return entries


def _git_show_text(repo: Path, rev: str, path: str) -> str | None:
    proc = _git(repo, "show", f"{rev}:{path}", check=False)
    if proc.returncode != 0:
        return None
    return proc.stdout.decode("utf-8", errors="replace")


def _git_diff_names(repo: Path, base: str, head: str) -> list[str]:
    proc = _git(repo, "diff", "--name-only", "--no-renames", "-z", base, head)
    return [
        p.decode("utf-8", errors="surrogateescape")
        for p in proc.stdout.split(b"\0")
        if p
    ]


def _unit_source(unit: dict[str, Any]) -> str:
    return str(unit.get("source") or unit.get("path") or "").replace("\\", "/")


def _check_units_invariants(
    base_doc: dict[str, Any] | None,
    head_doc: dict[str, Any],
    trusted: bool = False,
) -> list[str]:
    problems: list[str] = []
    if not isinstance(head_doc, dict) or not isinstance(head_doc.get("units"), list):
        return ["build/units.json must be a JSON object with a 'units' list"]

    head_addrs: dict[str, int] = {}
    for unit in head_doc["units"]:
        src = _unit_source(unit)
        seen_in_unit: set[str] = set()
        for fn in unit.get("functions", []):
            if "address" not in fn:
                problems.append(f"build/units.json unit {src}: function missing address")
                continue
            addr = _norm_addr(fn["address"])
            size = int(fn.get("size", 0))
            if addr in seen_in_unit:
                problems.append(
                    f"build/units.json unit {src}: duplicate function address {addr}"
                )
            seen_in_unit.add(addr)
            if addr in head_addrs:
                head_addrs[addr] = max(head_addrs[addr], size)
            else:
                head_addrs[addr] = size

    head_ranges = [(int(addr, 16), int(addr, 16) + sz) for addr, sz in head_addrs.items()]
    if base_doc and isinstance(base_doc.get("units"), list):
        for unit in base_doc["units"]:
            for fn in unit.get("functions", []):
                if "address" not in fn:
                    continue
                addr = _norm_addr(fn["address"])
                base_size = int(fn.get("size", 0))
                if addr not in head_addrs:
                    base_start = int(addr, 16)
                    base_end = base_start + base_size
                    if trusted and any(lo <= base_start and base_end <= hi for lo, hi in head_ranges):
                        continue
                    problems.append(
                        f"build/units.json dropped previously listed function {addr}"
                    )
                elif head_addrs[addr] < base_size:
                    problems.append(
                        f"build/units.json shrunk function {addr} from {base_size} to {head_addrs[addr]}"
                    )
    return problems


def _partition_shards(items: list[dict[str, Any]], max_shards: int) -> list[list[dict[str, Any]]]:
    if not items:
        return []
    count = max(1, min(int(max_shards), len(items)))
    shards: list[list[dict[str, Any]]] = [[] for _ in range(count)]
    for idx, item in enumerate(items):
        shards[idx % count].append(item)
    return shards


def compute_plan(
    repo: Path,
    base: str,
    head: str,
    trusted: bool = False,
    max_shards: int = 4,
) -> dict[str, Any]:
    base_sha = _git_rev_parse(repo, base)
    head_sha = _git_rev_parse(repo, head)

    base_tree = _git_ls_tree(repo, base_sha)
    head_tree = _git_ls_tree(repo, head_sha)
    changed_files = sorted(_git_diff_names(repo, base_sha, head_sha))

    problems: list[str] = []
    for path in changed_files:
        if not is_allowed_path(path, trusted=trusted):
            problems.append(f"disallowed path: {path}")
        head_entry = head_tree.get(path)
        if head_entry is not None and head_entry[0] not in REGULAR_MODES:
            problems.append(
                f"symlink or non-regular file in HEAD: {path} (mode {head_entry[0]})"
            )

    base_units_raw = _git_show_text(repo, base_sha, "build/units.json")
    head_units_raw = _git_show_text(repo, head_sha, "build/units.json")
    base_units_doc: dict[str, Any] | None = None
    head_units_doc: dict[str, Any] | None = None

    if base_units_raw is not None:
        try:
            base_units_doc = json.loads(base_units_raw)
        except json.JSONDecodeError as exc:
            problems.append(f"invalid base build/units.json: {exc}")

    if "build/units.json" in changed_files:
        if head_units_raw is None:
            problems.append("build/units.json was deleted")
        else:
            try:
                head_units_doc = json.loads(head_units_raw)
            except json.JSONDecodeError as exc:
                problems.append(f"invalid build/units.json: {exc}")
            else:
                problems.extend(
                    _check_units_invariants(base_units_doc, head_units_doc, trusted=trusted)
                )
    elif head_units_raw is not None:
        try:
            head_units_doc = json.loads(head_units_raw)
        except json.JSONDecodeError as exc:
            problems.append(f"invalid build/units.json: {exc}")

    # Determine which source/header files actually changed semantically (ignoring comments/whitespace).
    code_changed: set[str] = set()
    for path in changed_files:
        if not path.startswith(UNTRUSTED_PREFIXES):
            continue
        in_base = path in base_tree and base_tree[path][0] in REGULAR_MODES
        in_head = path in head_tree and head_tree[path][0] in REGULAR_MODES
        if not in_base or not in_head:
            code_changed.add(path)
            continue
        base_text = _git_show_text(repo, base_sha, path) or ""
        head_text = _git_show_text(repo, head_sha, path) or ""
        if code_only(base_text) != code_only(head_text):
            code_changed.add(path)

    head_units_list = (head_units_doc or {}).get("units", [])
    base_units_map = {
        _unit_source(u): u for u in (base_units_doc or {}).get("units", [])
    }

    affected_files: set[str] = set()
    if code_changed:
        all_src_files = sorted(
            p
            for p, (mode, _sha) in head_tree.items()
            if p.startswith(UNTRUSTED_PREFIXES) and mode in REGULAR_MODES
        )
        texts: dict[str, str] = {}
        for p in all_src_files:
            txt = _git_show_text(repo, head_sha, p)
            if txt is not None:
                texts[p] = txt
        graph = include_graph_from_texts(texts)
        affected_files = transitive_includers(graph, code_changed)

    affected_units: list[dict[str, Any]] = []
    seen_units: set[str] = set()
    for unit in head_units_list:
        src = _unit_source(unit)
        if not src or src in seen_units:
            continue
        unit_changed = (
            "build/units.json" in changed_files and base_units_map.get(src) != unit
        )
        if src in affected_files or unit_changed:
            seen_units.add(src)
            affected_units.append(unit)

    affected_units.sort(key=_unit_source)
    shards = _partition_shards(affected_units, max_shards=max_shards)
    compilers = sorted({str(u.get("compiler") or "msvc4") for u in affected_units})

    return {
        "base_sha": base_sha,
        "head_sha": head_sha,
        "problems": problems,
        "build": bool(shards) and not problems,
        "compilers": compilers,
        "shards": shards,
        "changed_files": changed_files,
    }


def _compile_unit_obj(
    compiler_mod: Any,
    src_path: Path,
    obj_path: Path,
    compiler_name: str,
    flags: list[str] | str,
    wt_root: Path,
) -> None:
    tool = "wcc386" if compiler_name == "watcom" else "cl"
    flag_list = shlex.split(flags) if isinstance(flags, str) else list(flags or [])
    inc_dir = wt_root / "include"
    if tool == "wcc386":
        args = [*flag_list, f"-i={inc_dir}", f"-fo={obj_path}", str(src_path)]
    else:
        args = ["/c", "/nologo", *flag_list, f"/I{inc_dir}", str(src_path), f"/Fo{obj_path}"]
    rc = compiler_mod.run(tool, compiler_name, args)
    if rc != 0 or not obj_path.is_file():
        raise RuntimeError(f"compiler exited with status {rc} for {src_path}")


def _compare_unit_at_commits(
    base_wt: Path,
    head_wt: Path,
    unit: dict[str, Any],
    work_dir: Path,
    compiler_mod: Any,
    coff_cls: Any,
) -> list[dict[str, Any]]:
    src = _unit_source(unit)
    compiler_name = unit.get("compiler", "msvc4")
    flags = unit.get("flags", "/O2 /MT")
    functions = unit.get("functions", [])
    symbols_map = unit.get("symbols") or {}

    base_src = base_wt / src
    head_src = head_wt / src
    if not head_src.is_file():
        return [
            {
                "unit": src,
                "address": fn.get("address"),
                "name": fn.get("symbol") or fn.get("name"),
                "status": "error",
                "detail": f"missing head source: {src}",
            }
            for fn in functions
        ]

    base_obj = work_dir / (hashlib.sha1(src.encode()).hexdigest() + ".base.obj")
    head_obj = work_dir / (hashlib.sha1(src.encode()).hexdigest() + ".head.obj")

    head_coff = None
    base_coff = None
    try:
        _compile_unit_obj(compiler_mod, head_src, head_obj, compiler_name, flags, head_wt)
        head_coff = coff_cls(head_obj)
    except Exception as exc:
        return [
            {
                "unit": src,
                "address": fn.get("address"),
                "name": fn.get("symbol") or fn.get("name"),
                "status": "error",
                "detail": f"head compile/parse failed: {exc}",
            }
            for fn in functions
        ]

    if base_src.is_file():
        try:
            _compile_unit_obj(compiler_mod, base_src, base_obj, compiler_name, flags, base_wt)
            base_coff = coff_cls(base_obj)
        except Exception as exc:
            return [
                {
                    "unit": src,
                    "address": fn.get("address"),
                    "name": fn.get("symbol") or fn.get("name"),
                    "status": "error",
                    "detail": f"base compile/parse failed: {exc}",
                }
                for fn in functions
            ]

    results: list[dict[str, Any]] = []
    for fn in functions:
        sym_name = fn.get("symbol") or fn.get("name")
        addr = fn.get("address")
        fn_size = fn.get("size")
        if base_coff is None:
            results.append(
                {
                    "unit": src,
                    "address": addr,
                    "name": sym_name,
                    "status": "match",
                    "detail": "new unit compiled cleanly (no base object)",
                }
            )
            continue

        base_fn = _extract_coff_function(base_coff, sym_name, size=fn_size, symbols_map=symbols_map)
        head_fn = _extract_coff_function(head_coff, sym_name, size=fn_size, symbols_map=symbols_map)
        if base_fn is None or head_fn is None:
            results.append(
                {
                    "unit": src,
                    "address": addr,
                    "name": sym_name,
                    "status": "error",
                    "detail": f"symbol not found in COFF: {sym_name}",
                }
            )
            continue

        if base_fn == head_fn:
            results.append(
                {
                    "unit": src,
                    "address": addr,
                    "name": sym_name,
                    "status": "match",
                    "detail": "identical bytes and relocations",
                }
            )
        else:
            results.append(
                {
                    "unit": src,
                    "address": addr,
                    "name": sym_name,
                    "status": "mismatch",
                    "detail": "normalized bytes or relocation targets differ",
                }
            )
    return results


def _extract_coff_function(
    coff: Any,
    symbol_name: str | None,
    size: int | None = None,
    symbols_map: dict[str, Any] | None = None,
) -> Any:
    if symbol_name is None:
        return None
    if hasattr(coff, "normalized_function"):
        return coff.normalized_function(symbol_name)
    if hasattr(coff, "function"):
        return coff.function(symbol_name)
    if hasattr(coff, "functions") and isinstance(coff.functions, dict):
        return coff.functions.get(symbol_name)
    if hasattr(coff, "named") and hasattr(coff, "sections") and hasattr(coff, "symbols"):
        sym = None
        for cand in (symbol_name, f"_{symbol_name}" if not symbol_name.startswith("_") else symbol_name):
            found = coff.named(cand)
            if found is not None and found["section"] > 0:
                sym = found
                break
        if sym is None:
            return None
        sec = coff.sections[sym["section"]]
        start = int(sym["value"])
        if size is not None:
            extent = min(int(size), len(sec["data"]) - start)
        else:
            sym_iter = coff.symbols.values() if isinstance(coff.symbols, dict) else coff.symbols
            later = [
                int(s["value"])
                for s in sym_iter
                if s is not None
                and s["section"] == sym["section"]
                and int(s["value"]) > start
                and s.get("storage") not in (6, 101)
                and not (s.get("storage") == 3 and str(s.get("name", "")).startswith("$L"))
            ]
            end = min(later) if later else len(sec["data"])
            extent = max(0, end - start)
        code = bytearray(sec["data"][start : start + extent])
        norm_relocs: list[tuple[int, int, str, int]] = []
        for off, sym_idx, kind in sec["relocs"]:
            if start <= off and off + 4 <= start + extent:
                rel = off - start
                addend = struct.unpack_from("<I", sec["data"], off)[0]
                code[rel : rel + 4] = b"\x00\x00\x00\x00"
                target_sym = coff.symbols[sym_idx]
                target_name = target_sym["name"] if target_sym is not None else f"<sym:{sym_idx}>"
                if (
                    target_sym is not None
                    and target_sym["section"] == sym["section"]
                    and start <= int(target_sym["value"]) < start + extent
                    and (target_sym.get("storage") == 6 or target_name.startswith("$L"))
                ):
                    resolved = f"<local:+0x{int(target_sym['value']) - start:x}>"
                elif symbols_map and target_name in symbols_map:
                    resolved = _norm_addr(symbols_map[target_name])
                else:
                    resolved = target_name
                norm_relocs.append((rel, kind, resolved, addend))
        norm_relocs.sort()
        return (bytes(code), tuple(norm_relocs))
    return None


def cmd_plan(args: argparse.Namespace) -> int:
    repo = Path(args.repo).resolve()
    plan = compute_plan(
        repo=repo,
        base=args.base,
        head=args.head,
        trusted=args.trusted,
        max_shards=args.max_shards,
    )
    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(plan, indent=2) + "\n", encoding="utf-8")
    return 1 if plan["problems"] else 0


def cmd_shard(args: argparse.Namespace) -> int:
    # Lazy imports so compare_builds works standalone without compiler/compare modules.
    import compiler as compiler_mod
    from compare import Coff

    repo = Path(args.repo).resolve()
    plan = json.loads(Path(args.plan).read_text(encoding="utf-8"))
    shards = plan.get("shards", [])
    shard_idx = int(args.shard)
    if shard_idx < 0 or shard_idx >= len(shards):
        raise ValueError(f"Shard index {shard_idx} out of range (0..{len(shards) - 1})")
    units = shards[shard_idx]

    tmp_root = Path(tempfile.mkdtemp(prefix="hexplore-shard-"))
    base_wt = tmp_root / "base"
    head_wt = tmp_root / "head"
    obj_dir = tmp_root / "objs"
    obj_dir.mkdir(parents=True, exist_ok=True)

    fn_results: list[dict[str, Any]] = []
    try:
        _git(repo, "worktree", "add", "--detach", str(base_wt), args.base_sha)
        _git(repo, "worktree", "add", "--detach", str(head_wt), args.head_sha)

        for unit in units:
            fn_results.extend(
                _compare_unit_at_commits(
                    base_wt, head_wt, unit, obj_dir, compiler_mod, Coff
                )
            )
    finally:
        for wt in (base_wt, head_wt):
            if wt.exists():
                _git(repo, "worktree", "remove", "--force", str(wt), check=False)
        shutil.rmtree(tmp_root, ignore_errors=True)

    mismatches = [r for r in fn_results if r["status"] == "mismatch"]
    errors = [r for r in fn_results if r["status"] == "error"]
    result = {
        "shard": shard_idx,
        "base_sha": args.base_sha,
        "head_sha": args.head_sha,
        "units": [_unit_source(u) for u in units],
        "functions": fn_results,
        "mismatches": mismatches,
        "errors": errors,
    }
    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    return 1 if (mismatches or errors) else 0


def format_report(
    plan: dict[str, Any], results: list[dict[str, Any]]
) -> tuple[str, bool]:
    problems: list[str] = list(plan.get("problems", []))
    all_fns: list[dict[str, Any]] = []
    mismatches: list[dict[str, Any]] = []
    errors: list[dict[str, Any]] = []

    for res in results:
        for fn in res.get("functions", []):
            all_fns.append(fn)
            if fn.get("status") == "mismatch":
                mismatches.append(fn)
            elif fn.get("status") == "error":
                errors.append(fn)
            elif fn.get("status") not in ("match", None):
                errors.append(fn)
        for m in res.get("mismatches", []):
            if m not in mismatches:
                mismatches.append(m)
        for e in res.get("errors", []):
            if e not in errors:
                errors.append(e)

    ok = (not problems) and (not mismatches) and (not errors)
    verdict = "PASS" if ok else "FAIL"
    shards = plan.get("shards", [])
    unit_count = sum(len(s) for s in shards)

    lines = [
        f"## Build Comparison Report: {verdict}",
        "",
        f"- **Base:** `{plan.get('base_sha', '')[:12]}`",
        f"- **Head:** `{plan.get('head_sha', '')[:12]}`",
        f"- **Changed files:** {len(plan.get('changed_files', []))}",
        f"- **Affected units:** {unit_count} across {len(shards)} shard(s)",
        f"- **Build required:** `{bool(plan.get('build'))}`",
        f"- **Checked functions:** {len(all_fns)}",
    ]

    if problems:
        lines.extend(["", "### Problems", ""])
        for p in problems:
            lines.append(f"- {p}")

    if mismatches:
        lines.extend(["", "### Mismatches", ""])
        for m in mismatches:
            lines.append(
                f"- `{m.get('unit')}` `{m.get('name') or m.get('address')}`: {m.get('detail')}"
            )

    if errors:
        lines.extend(["", "### Errors", ""])
        for e in errors:
            lines.append(
                f"- `{e.get('unit')}` `{e.get('name') or e.get('address')}`: {e.get('detail')}"
            )

    if ok and not all_fns:
        lines.extend(["", "No build mismatches or policy problems detected."])
    elif ok:
        lines.extend(["", "All checked functions match identically."])

    return "\n".join(lines) + "\n", ok


def cmd_report(args: argparse.Namespace) -> int:
    plan = json.loads(Path(args.plan).read_text(encoding="utf-8"))
    results = [json.loads(Path(p).read_text(encoding="utf-8")) for p in args.results]
    markdown, ok = format_report(plan, results)
    print(markdown, end="")
    if args.summary:
        summary_path = Path(args.summary)
        summary_path.parent.mkdir(parents=True, exist_ok=True)
        summary_path.write_text(markdown, encoding="utf-8")
    return 0 if ok else 1


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    p_plan = sub.add_parser("plan", help="Plan affected units and shards between BASE and HEAD")
    p_plan.add_argument("base")
    p_plan.add_argument("head")
    p_plan.add_argument("--out", required=True)
    p_plan.add_argument("--repo", default=".")
    p_plan.add_argument("--trusted", action="store_true")
    p_plan.add_argument("--max-shards", type=int, default=4)

    p_shard = sub.add_parser("shard", help="Compile and compare one shard between two commits")
    p_shard.add_argument("repo")
    p_shard.add_argument("base_sha")
    p_shard.add_argument("head_sha")
    p_shard.add_argument("--plan", required=True)
    p_shard.add_argument("--shard", type=int, required=True)
    p_shard.add_argument("--out", required=True)

    p_report = sub.add_parser("report", help="Summarize plan and shard comparison results")
    p_report.add_argument("--plan", required=True)
    p_report.add_argument("results", nargs="*")
    p_report.add_argument("--summary", default=None)

    return parser


def main(argv: list[str] | None = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.command == "plan":
        return cmd_plan(args)
    if args.command == "shard":
        return cmd_shard(args)
    if args.command == "report":
        return cmd_report(args)
    return 2


if __name__ == "__main__":
    sys.exit(main())
