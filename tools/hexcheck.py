#!/usr/bin/env python3
"""Decompilation standards linter, disassembler, pack builder, and matcher CLI."""

from __future__ import annotations

import argparse
import json
import re
import sys
import tempfile
from pathlib import Path
from typing import Any

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_STANDARDS_PATH = REPO_ROOT / "build" / "standards.json"

DEFAULT_FIXES = {
    "Q3": "Use real C/C++ types from include/ and give every parameter and local a descriptive name.",
    "Q4": "Declare and use named struct/class fields in include/ instead of raw byte offsets.",
    "Q5": "Include the shared header from include/ instead of redefining the type locally.",
    "Q6": "Use the existing bound name for that address, or choose a unique name.",
    "Q7": "Rewrite the logic in idiomatic C/C++ that matches the compiler output, or document a verified exception.",
    "Q9": "Add // @hexplore 0xADDR and // src: <source> above the function definition and replace FUN_ placeholders once identified.",
}

_Q3_PATTERNS: tuple[tuple[str, re.Pattern[str]], ...] = (
    ("undefined type", re.compile(r"\bundefined[1248]\b")),
    ("decompiler helper macro", re.compile(r"\b(?:CONCAT|SUB|ZEXT|SEXT)\d+\b")),
    ("generated parameter name", re.compile(r"\bparam_\d+\b")),
    ("generated variable name", re.compile(r"\b[uifp]Var\d+\b")),
    ("generated stack local name", re.compile(r"\blocal_(?=[0-9a-fA-F]*[0-9])[0-9a-fA-F]+\b")),
    (
        "generated register input name",
        re.compile(
            r"\bin_(?:EAX|EBX|ECX|EDX|ESI|EDI|EBP|ESP|AX|BX|CX|DX|AL|BL|CL|DL|AH|BH|CH|DH|ST\d+|XMM\d+|STACK_[0-9a-fA-F]+)\b"
        ),
    ),
)

_BYTE_PTR_TYPES = r"(?:(?:unsigned|signed)\s+)?char|uint8_t|int8_t|BYTE|s8|u8"
_Q4_PATTERN = re.compile(
    rf"\*\s*(?:\([^()]*\*\s*\)\s*)?\(\s*\(\s*(?:const\s+)?(?:{_BYTE_PTR_TYPES})\s*\*\s*\)[^;\n]*\+\s*0x[0-9a-fA-F]+"
)

_Q7_ASM_PATTERN = re.compile(r"\b(?:__asm|_asm|asm)\s*(?:\{|\()")
_Q7_VOLATILE_PATTERN = re.compile(r"\bvolatile\b")

_Q9_SRC_TAG_PATTERN = re.compile(r"//\s*src\s*:")
_Q9_FUN_PLACEHOLDER_PATTERN = re.compile(r"\bFUN_[0-9a-fA-F]+\b")

_CONTROL_KEYWORDS = frozenset(
    {
        "if",
        "else",
        "for",
        "while",
        "do",
        "switch",
        "case",
        "default",
        "return",
        "sizeof",
        "alignof",
        "catch",
        "throw",
        "new",
        "delete",
        "typeof",
        "__attribute__",
        "__declspec",
        "asm",
        "_asm",
        "__asm",
    }
)

_STORAGE_AND_TYPE_KEYWORDS = frozenset(
    {
        "typedef",
        "extern",
        "struct",
        "class",
        "union",
        "enum",
        "using",
        "namespace",
        "return",
    }
)

_FUNC_DEF_RE = re.compile(
    r"^\s*(?:[A-Za-z_][A-Za-z0-9_:*&\s<>]*?\s+)?([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{"
)

_GLOBAL_VAR_RE = re.compile(
    r"^\s*(?:static\s+|const\s+|volatile\s+|unsigned\s+|signed\s+)*"
    r"(?:struct\s+|union\s+|enum\s+)?[A-Za-z_][A-Za-z0-9_<>:]*"
    r"(?:\s*[\*&]+\s*|\s+)"
    r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*(?:=[^;]+)?;"
)


def _strip_comments_and_strings(text: str) -> str:
    """Strip C/C++ comments and string/char literal bodies while preserving line numbers.

    - ``// ...`` comments are replaced with spaces up to (not including) newline.
    - ``/* ... */`` comments replace non-newline chars with spaces.
    - ``"..."`` and ``'...'`` literal bodies are emptied (keeping ``""`` / ``''`` and any newlines).
    """
    out: list[str] = []
    n = len(text)
    i = 0
    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""

        if ch == "/" and nxt == "/":
            out.append("  ")
            i += 2
            while i < n and text[i] != "\n":
                out.append(" ")
                i += 1
        elif ch == "/" and nxt == "*":
            out.append("  ")
            i += 2
            while i < n:
                if text[i] == "*" and i + 1 < n and text[i + 1] == "/":
                    out.append("  ")
                    i += 2
                    break
                out.append("\n" if text[i] == "\n" else " ")
                i += 1
        elif ch in ('"', "'"):
            quote = ch
            out.append(quote)
            i += 1
            while i < n:
                c = text[i]
                if c == "\\" and i + 1 < n:
                    if text[i + 1] == "\n":
                        out.append("\n")
                    i += 2
                    continue
                if c == quote:
                    out.append(quote)
                    i += 1
                    break
                if c == "\n":
                    out.append("\n")
                i += 1
        else:
            out.append(ch)
            i += 1
    return "".join(out)


def _load_standards(standards: dict[str, Any] | str | Path | None) -> dict[str, str]:
    fixes = dict(DEFAULT_FIXES)
    data: dict[str, Any] | None = None
    if isinstance(standards, dict):
        data = standards
    elif standards is not None:
        p = Path(standards)
        if p.is_file():
            data = json.loads(p.read_text(encoding="utf-8"))
    elif DEFAULT_STANDARDS_PATH.is_file():
        data = json.loads(DEFAULT_STANDARDS_PATH.read_text(encoding="utf-8"))
    if data and isinstance(data.get("rules"), list):
        for rule in data["rules"]:
            rid = rule.get("id")
            fix = rule.get("fix")
            if rid and fix:
                fixes[rid] = fix
    return fixes


def _parse_addr(value: int | str | None) -> int | None:
    if value is None:
        return None
    if isinstance(value, int):
        return value
    s = str(value).strip()
    if not s:
        return None
    return int(s, 0)


def _line_number(text: str, offset: int) -> int:
    return text.count("\n", 0, offset) + 1


def _extract_type_definitions(stripped: str) -> list[tuple[str, str, int]]:
    """Return list of (kind, name, line_no) for type definitions with a body '{'."""
    defs: list[tuple[str, str, int]] = []
    n = len(stripped)

    # 1. Tagged struct/class/union/enum <Name> [ : bases ] { ... }
    tagged_re = re.compile(r"\b(struct|class|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^{;]+)?\{")
    for m in tagged_re.finditer(stripped):
        kind, name = m.group(1), m.group(2)
        defs.append((kind, name, _line_number(stripped, m.start())))

    # 2. typedef struct|union|enum [tag] { ... } <AliasName>;
    td_re = re.compile(r"\btypedef\s+(struct|union|enum)(?:\s+[A-Za-z_][A-Za-z0-9_]*)?\s*\{")
    alias_re = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:,\s*[*\s]*[A-Za-z_][A-Za-z0-9_]*)*\s*;")
    for m in td_re.finditer(stripped):
        brace_start = m.end() - 1
        depth = 0
        pos = brace_start
        while pos < n:
            if stripped[pos] == "{":
                depth += 1
            elif stripped[pos] == "}":
                depth -= 1
                if depth == 0:
                    pos += 1
                    break
            pos += 1
        if depth == 0:
            am = alias_re.match(stripped[pos:])
            if am:
                defs.append((m.group(1), am.group(1), _line_number(stripped, m.start())))

    return defs


def _collect_shared_types(include_dir: str | Path) -> set[str]:
    inc = Path(include_dir)
    if not inc.is_dir():
        return set()
    shared: set[str] = set()
    for ext in ("*.h", "*.hpp"):
        for hdr in inc.rglob(ext):
            try:
                content = hdr.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            stripped = _strip_comments_and_strings(content)
            for _, name, _ in _extract_type_definitions(stripped):
                shared.add(name)
    return shared


def _extract_top_level_defs(stripped: str) -> list[tuple[str, str, int]]:
    """Best-effort extraction of top-level function and global variable definitions.

    Returns list of (kind, name, line_no) where kind is 'func' or 'var'.
    """
    results: list[tuple[str, str, int]] = []
    depth = 0
    buf: list[str] = []
    buf_start_line = 1
    lines = stripped.splitlines()

    for lineno, line in enumerate(lines, start=1):
        if depth == 0:
            # Skip preprocessor directives.
            if line.lstrip().startswith("#"):
                continue
            if not buf and line.strip():
                buf_start_line = lineno
            if line.strip():
                buf.append(line)

        if depth == 0 and buf:
            joined = "\n".join(buf)
            if "{" in line:
                before_brace = joined.split("{", 1)[0] + "{"
                m = _FUNC_DEF_RE.match(before_brace)
                if m:
                    name = m.group(1)
                    if name not in _CONTROL_KEYWORDS:
                        results.append(("func", name, buf_start_line))
                buf.clear()
            elif ";" in line:
                first_kw_match = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)", joined)
                first_kw = first_kw_match.group(1) if first_kw_match else ""
                if first_kw not in _STORAGE_AND_TYPE_KEYWORDS:
                    stmt = joined.split(";", 1)[0] + ";"
                    # Exclude function prototypes like `int foo(int x);`
                    if "(" not in stmt.split("=")[0]:
                        m = _GLOBAL_VAR_RE.match(stmt)
                        if m:
                            name = m.group(1)
                            if name not in _CONTROL_KEYWORDS and name not in _STORAGE_AND_TYPE_KEYWORDS:
                                results.append(("var", name, buf_start_line))
                buf.clear()

        for ch in line:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth = max(0, depth - 1)
                if depth == 0:
                    buf.clear()

    return results


def _load_symbols_map(symbols: dict[str, Any] | str | Path | None) -> dict[str, set[int]]:
    if symbols is None:
        return {}
    if isinstance(symbols, (str, Path)):
        p = Path(symbols)
        if not p.is_file():
            return {}
        data = json.loads(p.read_text(encoding="utf-8"))
    else:
        data = symbols

    mapping: dict[str, set[int]] = {}
    if "functions" in data or "data" in data:
        for bucket in ("functions", "data"):
            entries = data.get(bucket, {})
            if isinstance(entries, dict):
                for addr_str, name in entries.items():
                    if not name:
                        continue
                    addr_int = _parse_addr(addr_str)
                    if addr_int is not None:
                        mapping.setdefault(str(name), set()).add(addr_int)
    else:
        for name, addr_val in data.items():
            if not name:
                continue
            addr_int = _parse_addr(addr_val)
            if addr_int is not None:
                mapping.setdefault(str(name), set()).add(addr_int)
    return mapping


def _has_marker_in_window(raw_lines: list[str], lineno: int, markers: tuple[str, ...], lookback: int) -> bool:
    start = max(0, lineno - 1 - lookback)
    end = min(len(raw_lines), lineno)
    for idx in range(start, end):
        line = raw_lines[idx]
        if any(m in line for m in markers):
            return True
    return False


def lint_source(
    text: str,
    standards: dict[str, Any] | str | Path | None = None,
    include_dir: str | Path | None = None,
    symbols: dict[str, Any] | str | Path | None = None,
    target_address: int | str | None = None,
) -> dict[str, Any]:
    """Lint candidate C/C++ source against hexplore-decomp standards."""
    fixes = _load_standards(standards)
    raw_lines = text.splitlines()
    stripped = _strip_comments_and_strings(text)
    stripped_lines = stripped.splitlines()

    refused: list[dict[str, Any]] = []
    flags: list[dict[str, Any]] = []

    # Q3: No decompiler leftovers
    for lineno, line in enumerate(stripped_lines, start=1):
        for desc, pat in _Q3_PATTERNS:
            for m in pat.finditer(line):
                refused.append(
                    {
                        "rule": "Q3",
                        "line": lineno,
                        "message": f"Decompiler leftover ({desc}): '{m.group(0)}'",
                        "fix": fixes["Q3"],
                    }
                )

    # Q4: Fields by name (raw byte-pointer offset arithmetic)
    for lineno, line in enumerate(stripped_lines, start=1):
        if _Q4_PATTERN.search(line):
            if not _has_marker_in_window(raw_lines, lineno, ("// RULE-EXCEPTION: Q4",), lookback=1):
                refused.append(
                    {
                        "rule": "Q4",
                        "line": lineno,
                        "message": "Raw byte-pointer offset arithmetic detected.",
                        "fix": fixes["Q4"],
                    }
                )

    # Q5: Shared types only
    if include_dir is not None:
        shared_types = _collect_shared_types(include_dir)
        if shared_types:
            seen_q5: set[tuple[str, int]] = set()
            for kind, name, lineno in _extract_type_definitions(stripped):
                if name in shared_types and (name, lineno) not in seen_q5:
                    seen_q5.add((name, lineno))
                    refused.append(
                        {
                            "rule": "Q5",
                            "line": lineno,
                            "message": f"Private redefinition of shared {kind} '{name}' already defined in include/.",
                            "fix": fixes["Q5"],
                        }
                    )

    # Q6: One name, one address, one definition
    top_defs = _extract_top_level_defs(stripped)
    sym_map = _load_symbols_map(symbols)
    target_addr_int = _parse_addr(target_address)
    if sym_map:
        for _, name, lineno in top_defs:
            bound_addrs = sym_map.get(name)
            if not bound_addrs:
                continue
            if target_addr_int is not None:
                conflicts = sorted(a for a in bound_addrs if a != target_addr_int)
                if conflicts:
                    conflict_str = ", ".join(f"0x{a:08x}" for a in conflicts)
                    refused.append(
                        {
                            "rule": "Q6",
                            "line": lineno,
                            "message": (
                                f"Symbol '{name}' is already bound to {conflict_str}, "
                                f"conflicting with target 0x{target_addr_int:08x}."
                            ),
                            "fix": fixes["Q6"],
                        }
                    )
            elif len(bound_addrs) > 1:
                conflict_str = ", ".join(f"0x{a:08x}" for a in sorted(bound_addrs))
                refused.append(
                    {
                        "rule": "Q6",
                        "line": lineno,
                        "message": f"Symbol '{name}' is bound to multiple addresses: {conflict_str}.",
                        "fix": fixes["Q6"],
                    }
                )

    # Q7: No fakematches or unannotated inline assembly
    for lineno, line in enumerate(stripped_lines, start=1):
        if _Q7_ASM_PATTERN.search(line):
            if not _has_marker_in_window(
                raw_lines, lineno, ("// ORIGINAL-ASM:", "// RULE-EXCEPTION: Q7"), lookback=2
            ):
                refused.append(
                    {
                        "rule": "Q7",
                        "line": lineno,
                        "message": "Unannotated inline assembly block.",
                        "fix": fixes["Q7"],
                    }
                )
        if _Q7_VOLATILE_PATTERN.search(line):
            if not _has_marker_in_window(raw_lines, lineno, ("// RULE-EXCEPTION: Q7",), lookback=2):
                refused.append(
                    {
                        "rule": "Q7",
                        "line": lineno,
                        "message": "Unannotated 'volatile' keyword.",
                        "fix": fixes["Q7"],
                    }
                )

    # Q9: Real names with provenance tags (flags, not refusals)
    if not _Q9_SRC_TAG_PATTERN.search(text):
        flags.append(
            {
                "rule": "Q9",
                "line": 1,
                "message": "Missing provenance comment (// src: EXE|CRT_LIB|COMMUNITY|GUESS).",
                "fix": fixes["Q9"],
            }
        )

    for kind, name, lineno in top_defs:
        if kind == "func" and _Q9_FUN_PLACEHOLDER_PATTERN.fullmatch(name):
            flags.append(
                {
                    "rule": "Q9",
                    "line": lineno,
                    "message": f"Placeholder function name '{name}' should be replaced with a real name.",
                    "fix": fixes["Q9"],
                }
            )

    return {
        "refused": refused,
        "flags": flags,
        "ok": len(refused) == 0,
    }


def _load_json_opt(val: Any) -> Any:
    if val is None:
        return None
    if isinstance(val, (dict, list)):
        return val
    p = Path(val)
    if p.is_file():
        return json.loads(p.read_text(encoding="utf-8"))
    return None


def _read_data_string(sections: list[tuple[int, int, bool, bytes]], va: int, min_len: int = 4, max_len: int = 120) -> str | None:
    for start, end, is_exec, data in sections:
        if not is_exec and start <= va < end:
            off = va - start
            chunk = data[off : min(len(data), off + max_len)]
            nul = chunk.find(b"\x00")
            if nul != -1:
                chunk = chunk[:nul]
            if len(chunk) >= min_len and all(0x20 <= b <= 0x7E for b in chunk):
                return chunk.decode("ascii")
    return None


def disassemble_function(
    exe_path: str | Path,
    address: int | str,
    size: int | None = None,
    symbols: dict[str, Any] | str | Path | None = None,
    function_index: list[dict[str, Any]] | str | Path | None = None,
) -> str:
    """Disassemble a function from a PE32 executable with resolved symbols and strings."""
    import pefile
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM

    addr_int = _parse_addr(address)
    if addr_int is None:
        raise ValueError(f"Invalid address: {address!r}")

    pe = pefile.PE(str(exe_path))
    image_base = int(pe.OPTIONAL_HEADER.ImageBase)
    sym_data = _load_json_opt(symbols) or {}
    idx_data = _load_json_opt(function_index) or []

    func_names: dict[int, str] = {}
    import_names: dict[int, str] = {}
    data_names: dict[int, str] = {}

    if isinstance(sym_data, dict):
        for k, v in (sym_data.get("functions") or {}).items():
            a = _parse_addr(k)
            if a is not None and v:
                func_names[a] = str(v)
        for k, v in (sym_data.get("imports") or {}).items():
            a = _parse_addr(k)
            if a is not None and v:
                import_names[a] = str(v)
        for k, v in (sym_data.get("data") or {}).items():
            a = _parse_addr(k)
            if a is not None and v:
                data_names[a] = str(v)

    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            dll_name = entry.dll.decode("ascii", errors="replace") if isinstance(entry.dll, bytes) else str(entry.dll)
            for imp in entry.imports:
                a = int(imp.address)
                if a not in import_names:
                    fn = imp.name.decode("ascii", errors="replace") if imp.name else f"ord_{imp.ordinal}"
                    import_names[a] = f"{dll_name}!{fn}"

    idx_entry: dict[str, Any] | None = None
    if isinstance(idx_data, list):
        for item in idx_data:
            a = _parse_addr(item.get("address"))
            if a is not None:
                if item.get("name") and a not in func_names:
                    func_names[a] = str(item["name"])
                if a == addr_int:
                    idx_entry = item

    sections: list[tuple[int, int, bool, bytes]] = []
    target_data: bytes | None = None
    for sec in pe.sections:
        va = image_base + int(sec.VirtualAddress)
        vsize = int(sec.Misc_VirtualSize or 0)
        rsize = int(sec.SizeOfRawData or 0)
        fb = min(vsize, rsize) if (vsize > 0 and rsize > 0) else rsize
        is_exec = bool(int(sec.Characteristics) & 0x20000000)
        raw = bytes(sec.get_data())[:fb] if fb > 0 else b""
        sections.append((va, va + fb, is_exec, raw))
        if va <= addr_int < va + fb:
            off = addr_int - va
            if size is None and idx_entry and idx_entry.get("size"):
                size = int(idx_entry["size"])
            if size is None:
                # Read up to 4096 bytes or section end.
                target_data = raw[off : min(fb, off + 4096)]
            else:
                target_data = raw[off : min(fb, off + size)]

    if target_data is None:
        raise ValueError(f"Address 0x{addr_int:08x} not found in any PE section.")

    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.detail = True

    lines: list[str] = []
    header_name = func_names.get(addr_int, f"FUN_{addr_int:08x}")
    lines.append(f"; {header_name} @ 0x{addr_int:08x} ({len(target_data)} bytes)")

    for insn in cs.disasm(target_data, addr_int):
        hex_bytes = " ".join(f"{b:02x}" for b in insn.bytes)
        comments: list[str] = []
        if insn.mnemonic in ("call", "jmp") and insn.operands:
            op = insn.operands[0]
            if op.type == X86_OP_IMM:
                t = int(op.imm) & 0xFFFFFFFF
                if t in func_names:
                    comments.append(func_names[t])
                elif t in import_names:
                    comments.append(import_names[t])
        for op in insn.operands:
            cand: int | None = None
            if op.type == X86_OP_MEM and op.mem.disp != 0:
                cand = int(op.mem.disp) & 0xFFFFFFFF
            elif op.type == X86_OP_IMM:
                cand = int(op.imm) & 0xFFFFFFFF
            if cand is None:
                continue
            if cand in import_names and import_names[cand] not in comments:
                comments.append(import_names[cand])
            elif cand in data_names and data_names[cand] not in comments:
                comments.append(data_names[cand])
            else:
                s = _read_data_string(sections, cand)
                if s is not None:
                    quoted = repr(s)
                    if quoted not in comments:
                        comments.append(quoted)

        comment_str = f"  ; {', '.join(comments)}" if comments else ""
        lines.append(f"0x{insn.address:08x}: {hex_bytes:<24} {insn.mnemonic} {insn.op_str}{comment_str}".rstrip())

    return "\n".join(lines) + "\n"


def _is_inside_tracked_dir(out_dir: Path) -> bool:
    resolved = out_dir.resolve()
    for protected in (REPO_ROOT / "src", REPO_ROOT / "build"):
        prot_res = protected.resolve()
        if resolved == prot_res or prot_res in resolved.parents:
            return True
    return False


def create_pack(
    exe_path: str | Path,
    address: int | str,
    out_dir: str | Path,
    compiler: str = "msvc4",
    flags: list[str] | None = None,
    symbols: dict[str, Any] | str | Path | None = None,
    function_index: list[dict[str, Any]] | str | Path | None = None,
    force: bool = False,
) -> Path:
    """Create a decompilation work pack directory with pack.json, disasm.txt, and starter.c."""
    out = Path(out_dir)
    if not force and _is_inside_tracked_dir(out):
        raise ValueError(f"Refusing to write pack inside tracked src/ or build/ directory: {out}")

    addr_int = _parse_addr(address)
    if addr_int is None:
        raise ValueError(f"Invalid address: {address!r}")
    addr_hex = f"0x{addr_int:08x}"

    sym_data = _load_json_opt(symbols) or {}
    idx_data = _load_json_opt(function_index) or []

    func_names: dict[int, str] = {}
    if isinstance(sym_data, dict):
        for k, v in (sym_data.get("functions") or {}).items():
            a = _parse_addr(k)
            if a is not None and v:
                func_names[a] = str(v)

    idx_entry: dict[str, Any] | None = None
    if isinstance(idx_data, list):
        for item in idx_data:
            a = _parse_addr(item.get("address"))
            if a is not None:
                if item.get("name") and a not in func_names:
                    func_names[a] = str(item["name"])
                if a == addr_int:
                    idx_entry = item

    size = int(idx_entry["size"]) if idx_entry and idx_entry.get("size") is not None else None
    symbol_name = func_names.get(addr_int) or (idx_entry.get("name") if idx_entry else None) or f"FUN_{addr_int:08x}"
    strings = list(idx_entry.get("strings", [])) if idx_entry else []

    disasm_text = disassemble_function(
        exe_path=exe_path,
        address=addr_int,
        size=size,
        symbols=sym_data,
        function_index=idx_data,
    )

    # Extract direct callees from disassembly.
    callees: list[str] = []
    seen_callees: set[str] = set()
    for line in disasm_text.splitlines():
        m = re.search(r"\bcall\s+(0x[0-9a-fA-F]+)", line)
        if m:
            c = f"0x{int(m.group(1), 16):08x}"
            if c not in seen_callees:
                seen_callees.add(c)
                callees.append(c)

    if size is None:
        # Derive byte size from disassembled instruction hex tokens.
        total = 0
        for line in disasm_text.splitlines():
            m = re.match(r"^0x[0-9a-fA-F]+:\s+((?:[0-9a-fA-F]{2}\s+)+)", line)
            if m:
                total += len(m.group(1).split())
        size = total

    # Auto-populate symbols referenced by instructions in disassembly.
    import pefile

    data_ranges: list[tuple[int, int]] = []
    pe = pefile.PE(str(exe_path), fast_load=True)
    try:
        pe_base = int(pe.OPTIONAL_HEADER.ImageBase)
        for sec in pe.sections:
            chars = int(sec.Characteristics)
            if not (chars & 0x20000000):  # not IMAGE_SCN_MEM_EXECUTE
                va_start = pe_base + int(sec.VirtualAddress)
                span_sz = max(int(sec.Misc_VirtualSize), int(sec.SizeOfRawData))
                data_ranges.append((va_start, va_start + span_sz))
    finally:
        pe.close()

    import_names: dict[int, str] = {}
    if isinstance(sym_data, dict):
        for k, v in (sym_data.get("imports") or {}).items():
            a = _parse_addr(k)
            if a is not None and v:
                s = str(v)
                import_names[a] = s.split("!", 1)[1] if "!" in s else s

    auto_symbols: dict[str, str] = {}
    for line in disasm_text.splitlines():
        m_line = re.match(r"^0x[0-9a-fA-F]+:\s+(?:[0-9a-fA-F]{2}\s+)+\s*([^;]*)", line)
        if not m_line:
            continue
        op_part = m_line.group(1)
        for m_hex in re.finditer(r"0x[0-9a-fA-F]+", op_part):
            ref_int = int(m_hex.group(0), 16)
            ref_hex = f"0x{ref_int:08x}"
            if ref_int in func_names:
                fn = func_names[ref_int]
                auto_symbols[fn] = ref_hex
                if not fn.startswith("_"):
                    auto_symbols[f"_{fn}"] = ref_hex
                auto_symbols[f"FUN_{ref_int:08x}"] = ref_hex
                auto_symbols[f"_FUN_{ref_int:08x}"] = ref_hex
            elif ref_int in import_names:
                imp_fn = import_names[ref_int]
                auto_symbols[f"__imp__{imp_fn}"] = ref_hex
            elif any(lo <= ref_int < hi for lo, hi in data_ranges):
                auto_symbols[f"DAT_{ref_int:08x}"] = ref_hex
                auto_symbols[f"_DAT_{ref_int:08x}"] = ref_hex
                auto_symbols[f"g_{ref_int:08x}"] = ref_hex
                auto_symbols[f"_g_{ref_int:08x}"] = ref_hex

    default_flags = list(flags) if flags is not None else ["/O2", "/G5"]
    pack_meta = {
        "address": addr_hex,
        "size": size,
        "symbol": symbol_name,
        "compiler": compiler,
        "flags": default_flags,
        "accept_also": [
            ["/O2"],
            ["/O1", "/G5"],
            ["/O1"],
            ["/Ox", "/G5"],
            ["/Ox"],
            ["/O2", "/G5", "/Oy-"],
            ["/O2", "/Oy-"],
            ["/Od"],
        ],
        "callees": callees,
        "strings": strings,
        "symbols": auto_symbols,
    }

    out.mkdir(parents=True, exist_ok=True)
    (out / "pack.json").write_text(json.dumps(pack_meta, indent=2) + "\n", encoding="utf-8")
    (out / "disasm.txt").write_text(disasm_text, encoding="utf-8")
    starter = (
        f"// @hexplore {addr_hex}\n"
        f"// src: GUESS\n"
        f"void {symbol_name}(void)\n"
        f"{{\n"
        f"}}\n"
    )
    (out / "starter.c").write_text(starter, encoding="utf-8")
    return out


def check_candidate(
    source_path: str | Path,
    pack_dir: str | Path,
    exe_path: str | Path | None = None,
    lint_only: bool = False,
    include_dir: str | Path | None = None,
    symbols: dict[str, Any] | str | Path | None = None,
) -> dict[str, Any]:
    """Lint and optionally compile+compare a candidate source file against a pack."""
    src_path = Path(source_path)
    pdir = Path(pack_dir)
    pack_meta = json.loads((pdir / "pack.json").read_text(encoding="utf-8"))
    source_text = src_path.read_text(encoding="utf-8")

    lint_res = lint_source(
        source_text,
        include_dir=include_dir,
        symbols=symbols,
        target_address=pack_meta.get("address"),
    )
    if not lint_res["ok"]:
        return {
            "verdict": "REFUSED BY THE STANDARDS",
            "lint": lint_res,
        }
    if lint_only:
        return {
            "verdict": "LINT OK",
            "lint": lint_res,
        }

    if exe_path is None:
        return {
            "verdict": "COMPILE ERROR",
            "lint": lint_res,
            "error": "Executable path (--exe) is required for full match verification.",
        }

    # Lazy imports so linting and unit tests work without compiler/compare modules loaded.
    import compare as cmp_mod
    import compiler as compiler_mod

    compiler_name = pack_meta.get("compiler", "msvc4")
    tool = "wcc386" if compiler_name == "watcom" else "cl"
    inc_dir = Path(include_dir) if include_dir else (REPO_ROOT / "include")
    base_flags = pack_meta.get("flags") or []
    accept_also = pack_meta.get("accept_also") or []
    flag_sets: list[list[str]] = [list(base_flags) if isinstance(base_flags, list) else str(base_flags).split()]
    for alt in accept_also:
        flag_sets.append(list(alt) if isinstance(alt, list) else str(alt).split())

    merged_symbols: dict[str, str] = dict(pack_meta.get("symbols") or {})
    for m_sym in re.finditer(
        r"//\s*@sym\s+([A-Za-z_?@$][A-Za-z0-9_?@$]*)\s+(0x[0-9a-fA-F]+)",
        source_text,
    ):
        sym_key = m_sym.group(1)
        sym_addr = f"0x{int(m_sym.group(2), 16):08x}"
        merged_symbols[sym_key] = sym_addr
        if not sym_key.startswith(("_", "?")):
            merged_symbols[f"_{sym_key}"] = sym_addr

    pe = cmp_mod.Pe(str(exe_path))
    target_addr = _parse_addr(pack_meta["address"])
    target_size = int(pack_meta["size"])
    symbol_name = pack_meta.get("symbol")

    best_mismatch: tuple[tuple[int, int], list[str], dict[str, Any], str] | None = None
    last_error = None
    for idx, fl in enumerate(flag_sets):
        with tempfile.TemporaryDirectory(prefix="hexcheck_") as tmpdir:
            obj_path = Path(tmpdir) / "candidate.obj"
            if tool == "wcc386":
                cmd_args = [*fl, f"-i={inc_dir}", f"-fo={obj_path}", str(src_path)]
            else:
                cmd_args = ["/c", "/nologo", *fl, f"/I{inc_dir}", str(src_path), f"/Fo{obj_path}"]
            try:
                rc = compiler_mod.run(tool, compiler_name, cmd_args)
            except Exception as exc:
                last_error = str(exc)
                continue
            if rc != 0 or not obj_path.is_file():
                last_error = f"Compilation failed with exit code {rc}."
                continue

            coff = cmp_mod.Coff(obj_path)
            resolved_sym = _resolve_coff_symbol(coff, symbol_name)
            if resolved_sym is None:
                last_error = f"Symbol {symbol_name!r} not found in compiled COFF object."
                continue

            manifest = {
                "symbols": merged_symbols,
                "functions": [
                    {
                        "address": pack_meta["address"],
                        "symbol": resolved_sym,
                        "size": target_size,
                    }
                ],
            }
            reports = cmp_mod.compare(coff, pe, manifest)
            report = reports[0]
            if report.get("verdict") == "match":
                sym = coff.named(resolved_sym)
                sec = coff.sections[sym["section"]]
                start = int(sym["value"])
                extent = int(report.get("compiled_extent", target_size))
                used_symbols: dict[str, str] = {}
                for rel_off, sym_idx, _kind in sec["relocs"]:
                    if start <= rel_off < start + extent:
                        t_sym = coff.symbols[sym_idx]
                        if t_sym is not None and t_sym["name"] in merged_symbols:
                            used_symbols[t_sym["name"]] = merged_symbols[t_sym["name"]]
                return {
                    "verdict": "MATCH",
                    "lint": lint_res,
                    "flags": fl,
                    "compare": report,
                    "symbols_used": used_symbols,
                }
            original_bytes = pe.read(target_addr, target_size)
            sym = coff.named(resolved_sym)
            sec = coff.sections[sym["section"]]
            extent = int(report.get("compiled_extent", target_size))
            compiled_bytes = sec["data"][sym["value"] : sym["value"] + extent]
            diff = cmp_mod.format_instruction_diff(original_bytes, compiled_bytes, target_addr)
            score = (
                len(report.get("byte_differences") or [])
                + abs(len(compiled_bytes) - target_size)
                + 4 * len(report.get("errors") or []),
                idx,
            )
            if best_mismatch is None or score < best_mismatch[0]:
                best_mismatch = (score, fl, report, diff)

    if best_mismatch is not None:
        _, best_flags, best_report, best_diff = best_mismatch
        return {
            "verdict": "MISMATCH",
            "lint": lint_res,
            "flags": best_flags,
            "compare": best_report,
            "diff": best_diff,
        }
    return {
        "verdict": "COMPILE ERROR",
        "lint": lint_res,
        "error": last_error or "Compilation failed.",
    }


def _resolve_coff_symbol(coff: Any, symbol_name: str | None) -> str | None:
    """Resolve target symbol name (raw or C-decorated) inside a parsed COFF object."""
    candidates: list[str] = []
    if symbol_name:
        candidates.append(symbol_name)
        if not symbol_name.startswith("_"):
            candidates.append(f"_{symbol_name}")
    for cand in candidates:
        sym = coff.named(cand)
        if sym is not None and sym["section"] > 0:
            return cand
    code_syms = [
        sym["name"]
        for sym in coff.by_name.values()
        if sym["section"] > 0 and (coff.sections[sym["section"]]["flags"] & 0x20000020)
    ]
    if len(code_syms) == 1:
        return code_syms[0]
    defined_all = [
        sym["name"]
        for sym in coff.by_name.values()
        if sym["section"] > 0
    ]
    if len(defined_all) == 1:
        return defined_all[0]
    return None


def _format_lint_report(res: dict[str, Any]) -> str:
    lines: list[str] = [f"Verdict: {res['verdict']}"]
    lint = res.get("lint", {})
    for item in lint.get("refused", []):
        lines.append(f"  REFUSE [{item['rule']}] line {item['line']}: {item['message']}")
        lines.append(f"    fix: {item['fix']}")
    for item in lint.get("flags", []):
        lines.append(f"  FLAG   [{item['rule']}] line {item['line']}: {item['message']}")
    if res.get("flags"):
        lines.append(f"  flags: {' '.join(res['flags'])}")
    if res.get("verdict") == "MISMATCH":
        for err in (res.get("compare") or {}).get("errors") or []:
            lines.append(f"  compare: {err}")
    if res.get("diff"):
        lines.append(res["diff"])
    if res.get("error"):
        lines.append(f"  error: {res['error']}")
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="hexplore-decomp linter, disassembler, pack builder, and checker.")
    parser.add_argument("source_file", nargs="?", help="Candidate C/C++ source file to check.")
    parser.add_argument("--disasm", help="Disassemble function at address.")
    parser.add_argument("--pack", help="Address (with --out) to create a pack, or pack directory when checking a source file.")
    parser.add_argument("--pack-dir", help="Pack directory containing pack.json.")
    parser.add_argument("--out", help="Output directory for --pack.")
    parser.add_argument("--exe", help="Path to target PE32 executable.")
    parser.add_argument("--size", type=int, help="Override function byte size for --disasm.")
    parser.add_argument("--compiler", default="msvc4", help="Compiler key for --pack.")
    parser.add_argument("--flags", nargs="*", default=None, help="Compiler flags for --pack.")
    parser.add_argument("--symbols", help="Path to symbols.json.")
    parser.add_argument("--function-index", help="Path to function_index.json.")
    parser.add_argument("--include-dir", default="include", help="Path to shared include directory for Q5 checks.")
    parser.add_argument("--lint-only", action="store_true", help="Run standards lint without compiling.")
    parser.add_argument("--force", action="store_true", help="Allow --pack inside tracked src/ or build/.")
    parser.add_argument("--json", action="store_true", help="Output JSON result.")
    args = parser.parse_args(argv)

    default_syms = args.symbols
    if default_syms is None and (REPO_ROOT / "build" / "symbols.json").is_file():
        default_syms = str(REPO_ROOT / "build" / "symbols.json")
    default_idx = args.function_index
    if default_idx is None and (REPO_ROOT / "build" / "function_index.json").is_file():
        default_idx = str(REPO_ROOT / "build" / "function_index.json")

    if args.disasm:
        if not args.exe:
            parser.error("--disasm requires --exe")
        text = disassemble_function(
            exe_path=args.exe,
            address=args.disasm,
            size=args.size,
            symbols=default_syms,
            function_index=default_idx,
        )
        sys.stdout.write(text)
        return 0

    if args.source_file:
        pdir = args.pack_dir or args.pack
        if not pdir:
            parser.error("Checking a source file requires --pack-dir <dir> (or --pack <dir>)")
        inc = args.include_dir if args.include_dir and Path(args.include_dir).is_dir() else None
        res = check_candidate(
            source_path=args.source_file,
            pack_dir=pdir,
            exe_path=args.exe,
            lint_only=args.lint_only,
            include_dir=inc,
            symbols=args.symbols,
        )
        if args.json:
            print(json.dumps(res, indent=2))
        else:
            print(_format_lint_report(res))
        return 0 if res["verdict"] in ("MATCH", "LINT OK") else 1

    if args.pack:
        if not args.exe or not args.out:
            parser.error("--pack <addr> requires --exe and --out")
        out_path = create_pack(
            exe_path=args.exe,
            address=args.pack,
            out_dir=args.out,
            compiler=args.compiler,
            flags=args.flags,
            symbols=default_syms,
            function_index=default_idx,
            force=args.force,
        )
        print(f"Created pack at {out_path}")
        return 0

    parser.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
