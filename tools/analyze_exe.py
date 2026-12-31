#!/usr/bin/env python3
"""PE32 executable analyzer for Hexplore (1998) matching decompilation.

Inspects headers, sections, imports, exports, Rich header, compiler/linker
fingerprints, discovers functions via seeds + CALL rel32 + x86 prologues,
computes canonical spans, call counts, and string references, and optionally
writes exe-byte-free metadata files into build/.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
from collections import defaultdict
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Sequence

import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

IMAGE_SCN_MEM_EXECUTE = 0x20000000

DIRECTX_DLL_PREFIXES = ("ddraw", "dsound", "dinput", "d3d", "winmm")
CRT_DLL_PREFIXES = ("msvcrt", "msvcr", "crtdll", "vcruntime")

PROLOGUE_PATTERNS: tuple[bytes, ...] = (
    b"\x55\x8b\xec",      # push ebp; mov ebp, esp
    b"\x83\xec",          # sub esp, imm8
    b"\x53\x56",          # push ebx; push esi
    b"\x56\x57",          # push esi; push edi
    b"\x6a\xff\x68",      # push -1; push imm32 (SEH)
    b"\xa1",              # mov eax, [addr]
)

WATCOM_MARKERS = (b"WATCOM", b"Watcom", b"Open Watcom")
BORLAND_MARKERS = (b"Borland", b"Embarcadero", b"Turbo C")

SUBSYSTEM_NAMES = {
    0: "UNKNOWN",
    1: "NATIVE",
    2: "WINDOWS_GUI",
    3: "WINDOWS_CUI",
    5: "OS2_CUI",
    7: "POSIX_CUI",
    9: "WINDOWS_CE_GUI",
}

_PRINTABLE_RE = re.compile(rb"[\x20-\x7e]{4,120}")


def _fmt_addr(addr: int) -> str:
    return f"0x{addr:08x}"


def _section_name(sec: Any) -> str:
    raw = sec.Name
    if isinstance(raw, bytes):
        return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")
    return str(raw)


def _file_backed_size(sec: Any) -> int:
    vsize = int(getattr(sec, "Misc_VirtualSize", 0) or 0)
    rsize = int(getattr(sec, "SizeOfRawData", 0) or 0)
    if rsize <= 0:
        return 0
    if vsize > 0:
        return min(vsize, rsize)
    return rsize


def _build_section_table(pe: pefile.PE) -> list[dict[str, Any]]:
    image_base = int(pe.OPTIONAL_HEADER.ImageBase)
    sections: list[dict[str, Any]] = []
    for sec in pe.sections:
        name = _section_name(sec)
        rva = int(sec.VirtualAddress)
        va = image_base + rva
        vsize = int(sec.Misc_VirtualSize)
        rsize = int(sec.SizeOfRawData)
        fb_size = _file_backed_size(sec)
        chars = int(sec.Characteristics)
        is_exec = bool(chars & IMAGE_SCN_MEM_EXECUTE)
        data = bytes(sec.get_data())[:fb_size] if fb_size > 0 else b""
        entropy = float(sec.get_entropy()) if rsize > 0 else 0.0
        sections.append(
            {
                "name": name,
                "rva": rva,
                "va": va,
                "va_hex": _fmt_addr(va),
                "virtual_size": vsize,
                "raw_size": rsize,
                "file_backed_size": fb_size,
                "characteristics": chars,
                "characteristics_hex": _fmt_addr(chars),
                "executable": is_exec,
                "entropy": round(entropy, 4),
                "data": data,
            }
        )
    return sections


def _find_section(sections: list[dict[str, Any]], va: int) -> dict[str, Any] | None:
    for sec in sections:
        end = sec["va"] + sec["file_backed_size"]
        if sec["va"] <= va < end:
            return sec
    return None


def _read_c_string(sections: list[dict[str, Any]], va: int, min_len: int = 4, max_len: int = 120) -> str | None:
    sec = _find_section(sections, va)
    if sec is None or sec["executable"]:
        return None
    offset = va - sec["va"]
    data = sec["data"]
    end = min(len(data), offset + max_len)
    chunk = data[offset:end]
    nul = chunk.find(b"\x00")
    if nul != -1:
        chunk = chunk[:nul]
    if len(chunk) < min_len:
        return None
    if all(0x20 <= b <= 0x7E for b in chunk):
        return chunk.decode("ascii")
    return None


def _classify_dll(dll_name: str) -> str | None:
    lower = dll_name.lower()
    stem = lower[:-4] if lower.endswith(".dll") else lower
    if any(stem.startswith(p) for p in DIRECTX_DLL_PREFIXES):
        return "directx"
    if any(stem.startswith(p) for p in CRT_DLL_PREFIXES):
        return "crt"
    return None


def _extract_imports(pe: pefile.PE) -> tuple[list[dict[str, Any]], dict[str, str]]:
    dll_entries: list[dict[str, Any]] = []
    iat_map: dict[str, str] = {}
    if not hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        return dll_entries, iat_map
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        dll_name = entry.dll.decode("ascii", errors="replace") if isinstance(entry.dll, bytes) else str(entry.dll)
        funcs: list[dict[str, Any]] = []
        for imp in entry.imports:
            if imp.name:
                func_name = imp.name.decode("ascii", errors="replace") if isinstance(imp.name, bytes) else str(imp.name)
            else:
                func_name = f"ord_{imp.ordinal}"
            addr = int(imp.address)
            addr_hex = _fmt_addr(addr)
            funcs.append({"name": func_name, "address": addr_hex, "ordinal": imp.ordinal})
            iat_map[addr_hex] = f"{dll_name}!{func_name}"
        dll_entries.append(
            {
                "dll": dll_name,
                "category": _classify_dll(dll_name),
                "functions": funcs,
            }
        )
    return dll_entries, iat_map


def _extract_exports(pe: pefile.PE) -> list[dict[str, Any]]:
    exports: list[dict[str, Any]] = []
    if not hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
        return exports
    image_base = int(pe.OPTIONAL_HEADER.ImageBase)
    for sym in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        name = sym.name.decode("ascii", errors="replace") if sym.name else f"ord_{sym.ordinal}"
        rva = int(sym.address)
        va = image_base + rva
        exports.append(
            {
                "name": name,
                "ordinal": int(sym.ordinal),
                "rva": _fmt_addr(rva),
                "va": _fmt_addr(va),
                "va_int": va,
            }
        )
    return exports


def _extract_rich_header(pe: pefile.PE) -> list[dict[str, int]]:
    try:
        rich = pe.parse_rich_header()
    except Exception:
        return []
    if not rich or "values" not in rich:
        return []
    values = rich["values"]
    entries: list[dict[str, int]] = []
    for i in range(0, len(values) - 1, 2):
        comp_id = int(values[i])
        count = int(values[i + 1])
        entries.append(
            {
                "prod_id": (comp_id >> 16) & 0xFFFF,
                "build_id": comp_id & 0xFFFF,
                "count": count,
            }
        )
    return entries


def _fingerprint_compiler(major_linker: int, minor_linker: int, raw_bytes: bytes) -> dict[str, str]:
    linker_version = f"{major_linker}.{minor_linker}"
    for marker in WATCOM_MARKERS:
        if marker in raw_bytes:
            return {
                "compiler": "Watcom",
                "evidence": f"Found signature string {marker.decode('ascii', errors='ignore')!r} (linker {linker_version})",
            }
    for marker in BORLAND_MARKERS:
        if marker in raw_bytes:
            return {
                "compiler": "Borland",
                "evidence": f"Found signature string {marker.decode('ascii', errors='ignore')!r} (linker {linker_version})",
            }
    if major_linker == 3 and minor_linker == 0:
        return {"compiler": "MSVC 4.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 3 and minor_linker == 10:
        return {"compiler": "MSVC 4.1", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 3:
        return {"compiler": "MSVC 4.x", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 4 and minor_linker == 20:
        return {"compiler": "MSVC 4.2", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 4:
        return {"compiler": "MSVC 4.x", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 5:
        return {"compiler": "MSVC 5.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 6 and minor_linker == 0:
        return {"compiler": "MSVC 6.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 6:
        return {"compiler": f"MSVC 6.x", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 7 and minor_linker == 10:
        return {"compiler": "MSVC 7.1", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 7:
        return {"compiler": "MSVC 7.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 8 and minor_linker == 0:
        return {"compiler": "MSVC 8.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 8:
        return {"compiler": "MSVC 8.x", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 9 and minor_linker == 0:
        return {"compiler": "MSVC 9.0", "evidence": f"PE linker version {linker_version}"}
    if major_linker == 9:
        return {"compiler": "MSVC 9.x", "evidence": f"PE linker version {linker_version}"}
    return {
        "compiler": f"Unknown (linker {linker_version})",
        "evidence": f"No known signature; PE linker version {linker_version}",
    }


def _matches_prologue(data: bytes, offset: int) -> bool:
    rem = data[offset:]
    if not rem:
        return False
    for pat in PROLOGUE_PATTERNS:
        if rem.startswith(pat):
            if pat == b"\xa1" and len(rem) < 5:
                continue
            return True
    return False


def _is_iat_thunk_at(data: bytes, offset: int, iat_addrs: set[int]) -> bool:
    if offset + 6 <= len(data) and data[offset : offset + 2] == b"\xff\x25":
        target = int.from_bytes(data[offset + 2 : offset + 6], "little")
        return not iat_addrs or target in iat_addrs
    return False


def _is_jmp_thunk_at(data: bytes, offset: int, cur_va: int, exec_sections: list[dict[str, Any]]) -> bool:
    if offset + 5 <= len(data) and data[offset] == 0xE9:
        rel = int.from_bytes(data[offset + 1 : offset + 5], "little", signed=True)
        target = cur_va + 5 + rel
        return _find_section(exec_sections, target) is not None
    return False


def _scan_prologues(
    exec_sections: list[dict[str, Any]],
    iat_addrs: set[int],
) -> set[int]:
    found: set[int] = set()
    for sec in exec_sections:
        data = sec["data"]
        base_va = sec["va"]
        n = len(data)
        if n == 0:
            continue

        # Check section start.
        if _matches_prologue(data, 0) or _is_iat_thunk_at(data, 0, iat_addrs):
            found.add(base_va)

        i = 0
        while i < n:
            b = data[i]
            after: int | None = None
            cc_count = 0
            if b in (0xCC, 0x90):
                j = i
                while j < n and data[j] in (0xCC, 0x90):
                    if data[j] == 0xCC:
                        cc_count += 1
                    j += 1
                after = j
                i = j
            elif b == 0xC3:
                after = i + 1
                i += 1
            elif b == 0xC2 and i + 2 < n:
                after = i + 3
                i += 3
            else:
                i += 1
                continue

            if after is not None and after < n:
                # Skip any trailing padding immediately following a ret.
                while after < n and data[after] in (0xCC, 0x90):
                    if data[after] == 0xCC:
                        cc_count += 1
                    after += 1
                if after < n:
                    cand_va = base_va + after
                    is_iat = _is_iat_thunk_at(data, after, iat_addrs)
                    if is_iat or (
                        (cand_va % 16 == 0 or cc_count >= 2)
                        and (
                            _matches_prologue(data, after)
                            or _is_jmp_thunk_at(data, after, cand_va, exec_sections)
                        )
                    ):
                        found.add(cand_va)
    return found


def _trim_padding(raw: bytes) -> bytes:
    end = len(raw)
    while end > 1 and raw[end - 1] in (0xCC, 0x90):
        end -= 1
    return raw[:end]


def _compute_spans(
    entries: set[int],
    exec_sections: list[dict[str, Any]],
) -> list[tuple[int, int, dict[str, Any]]]:
    """Return sorted list of (va, trimmed_size, section_dict)."""
    by_sec: dict[int, list[int]] = defaultdict(list)
    sec_map: dict[int, dict[str, Any]] = {}
    for va in entries:
        sec = _find_section(exec_sections, va)
        if sec is None:
            continue
        key = sec["va"]
        by_sec[key].append(va)
        sec_map[key] = sec

    spans: list[tuple[int, int, dict[str, Any]]] = []
    for sec_va in sorted(by_sec):
        sec = sec_map[sec_va]
        sec_end = sec["va"] + sec["file_backed_size"]
        addrs = sorted(set(by_sec[sec_va]))
        for idx, addr in enumerate(addrs):
            raw_end = addrs[idx + 1] if idx + 1 < len(addrs) else sec_end
            off_start = addr - sec["va"]
            off_end = raw_end - sec["va"]
            trimmed = _trim_padding(sec["data"][off_start:off_end])
            spans.append((addr, len(trimmed), sec))
    spans.sort(key=lambda item: item[0])
    return spans


def _is_thunk(raw: bytes, cs: Cs, va: int) -> bool:
    if len(raw) > 8 or not raw:
        return False
    if raw[:2] == b"\xff\x25" and len(raw) >= 6:
        return True
    if raw[0] == 0xE9 and len(raw) >= 5:
        insns = list(cs.disasm(raw, va, count=2))
        if len(insns) == 1 and insns[0].mnemonic == "jmp":
            return True
    return False


def _discover_functions(
    exec_sections: list[dict[str, Any]],
    all_sections: list[dict[str, Any]],
    entry_va: int,
    export_vas: set[int],
    iat_addrs: set[int],
    cs: Cs,
) -> tuple[list[dict[str, Any]], dict[int, bytes]]:
    discovered: set[int] = set()
    if _find_section(exec_sections, entry_va) is not None:
        discovered.add(entry_va)
    for eva in export_vas:
        if _find_section(exec_sections, eva) is not None:
            discovered.add(eva)

    discovered |= _scan_prologues(exec_sections, iat_addrs)

    # Iteratively follow CALL rel32 targets inside executable sections.
    inspected: set[int] = set()
    called_targets: set[int] = set()
    while True:
        spans = _compute_spans(discovered, exec_sections)
        new_targets: set[int] = set()
        for addr, size, sec in spans:
            if addr in inspected:
                continue
            inspected.add(addr)
            off = addr - sec["va"]
            code = sec["data"][off : off + size]
            for insn in cs.disasm(code, addr):
                if insn.mnemonic == "call" and insn.operands:
                    op = insn.operands[0]
                    if op.type == X86_OP_IMM:
                        target = int(op.imm) & 0xFFFFFFFF
                        if _find_section(exec_sections, target) is not None:
                            called_targets.add(target)
                            if target not in discovered:
                                new_targets.add(target)
        if not new_targets:
            break
        discovered |= new_targets
        # Re-inspect callers whose spans may have been split is unnecessary for finding new targets;
        # new targets themselves will be inspected on the next iteration.

    # Prune false aligned tails that are only reached by conditional branches inside another function.
    while True:
        spans = _compute_spans(discovered, exec_sections)
        to_prune: set[int] = set()
        for addr, size, sec in spans:
            off = addr - sec["va"]
            code = sec["data"][off : off + size]
            for insn in cs.disasm(code, addr):
                if insn.mnemonic.startswith("j") and insn.mnemonic != "jmp" and insn.operands:
                    op = insn.operands[0]
                    if op.type == X86_OP_IMM:
                        tgt = int(op.imm) & 0xFFFFFFFF
                        if (
                            tgt in discovered
                            and tgt != addr
                            and tgt != entry_va
                            and tgt not in export_vas
                            and tgt not in called_targets
                        ):
                            to_prune.add(tgt)
        if not to_prune:
            break
        discovered -= to_prune

    final_spans = _compute_spans(discovered, exec_sections)
    func_bytes: dict[int, bytes] = {}
    callers: dict[int, set[int]] = defaultdict(set)
    callees: dict[int, set[int]] = defaultdict(set)
    strings_map: dict[int, list[str]] = {}
    kind_map: dict[int, str] = {}

    span_set = {addr for addr, _, _ in final_spans}

    for addr, size, sec in final_spans:
        off = addr - sec["va"]
        raw = sec["data"][off : off + size]
        func_bytes[addr] = raw

        if addr == entry_va:
            kind_map[addr] = "entry"
        elif addr in export_vas:
            kind_map[addr] = "export"
        elif _is_thunk(raw, cs, addr):
            kind_map[addr] = "thunk"
        else:
            kind_map[addr] = "game"

        seen_strs: set[str] = set()
        found_strs: list[str] = []

        for insn in cs.disasm(raw, addr):
            if insn.mnemonic == "call" and insn.operands:
                op = insn.operands[0]
                if op.type == X86_OP_IMM:
                    target = int(op.imm) & 0xFFFFFFFF
                    if target in span_set:
                        callees[addr].add(target)
                        callers[target].add(addr)

            if len(found_strs) < 5:
                for op in insn.operands:
                    cand_va: int | None = None
                    if op.type == X86_OP_IMM:
                        cand_va = int(op.imm) & 0xFFFFFFFF
                    elif op.type == X86_OP_MEM and op.mem.disp != 0:
                        cand_va = int(op.mem.disp) & 0xFFFFFFFF
                    if cand_va is not None:
                        s = _read_c_string(all_sections, cand_va)
                        if s is not None and s not in seen_strs:
                            seen_strs.add(s)
                            found_strs.append(s)
                            if len(found_strs) >= 5:
                                break

        strings_map[addr] = found_strs

    functions: list[dict[str, Any]] = []
    for addr, size, sec in final_spans:
        addr_hex = _fmt_addr(addr)
        functions.append(
            {
                "address": addr_hex,
                "size": size,
                "section": sec["name"],
                "kind": kind_map[addr],
                "name": f"FUN_{addr:08x}",
                "callers_count": len(callers[addr]),
                "callees_count": len(callees[addr]),
                "strings": strings_map[addr],
            }
        )
    return functions, func_bytes


def _select_probes(
    functions: list[dict[str, Any]],
    func_bytes: dict[int, bytes],
    max_probes: int,
) -> list[list[Any]]:
    if max_probes <= 0 or not functions:
        return []
    eligible = [f for f in functions if f["kind"] != "thunk" and f["size"] >= 16]
    if not eligible:
        eligible = list(functions)
    n = len(eligible)
    if n <= max_probes:
        chosen = eligible
    elif max_probes == 1:
        chosen = [eligible[0]]
    else:
        indices = [round(i * (n - 1) / (max_probes - 1)) for i in range(max_probes)]
        chosen = [eligible[idx] for idx in indices]

    probes: list[list[Any]] = []
    for f in chosen:
        addr_int = int(f["address"], 16)
        raw = func_bytes[addr_int]
        digest = hashlib.sha256(raw).hexdigest()
        probes.append([f["address"], f["size"], digest])
    return probes


def _render_report(result: dict[str, Any]) -> str:
    pe_info = result["pe"]
    fp = result["fingerprint"]
    sections = result["sections"]
    imports = result["imports"]
    exports = result["exports"]
    rich = result["rich_header"]
    functions = result["function_index"]
    probes = result["image_check"]["probes"]

    lines: list[str] = []
    lines.append(f"# Executable Analysis Report: `{pe_info['filename']}`")
    lines.append("")
    lines.append("## Header Summary")
    lines.append("")
    lines.append(f"- **ImageBase**: `{pe_info['image_base']}`")
    lines.append(f"- **EntryPoint VA**: `{pe_info['entry_point']}`")
    lines.append(f"- **TimeDateStamp**: `{pe_info['timestamp_raw']}` (`{pe_info['timestamp_utc']}`)")
    lines.append(f"- **Linker Version**: `{pe_info['linker_version']}`")
    lines.append(f"- **Subsystem**: `{pe_info['subsystem_name']}` ({pe_info['subsystem']})")
    lines.append(f"- **Detected Compiler**: **{fp['compiler']}** ({fp['evidence']})")
    excluded = result["pe"].get("excluded_sections") or []
    if excluded:
        lines.append(f"- **Excluded Executable Sections**: {', '.join(f'`{name}`' for name in excluded)}")
    lines.append("")

    if rich:
        lines.append("## Rich Header")
        lines.append("")
        lines.append("| ProdID | BuildID | Count |")
        lines.append("|--------|---------|-------|")
        for r in rich:
            lines.append(f"| {r['prod_id']} | {r['build_id']} | {r['count']} |")
        lines.append("")

    lines.append("## Sections")
    lines.append("")
    lines.append("| Name | VA | VirtualSize | RawSize | Characteristics | Exec | Entropy |")
    lines.append("|------|----|-------------|---------|-----------------|------|---------|")
    for s in sections:
        lines.append(
            f"| `{s['name']}` | `{s['va_hex']}` | {s['virtual_size']} | {s['raw_size']} | "
            f"`{s['characteristics_hex']}` | {'yes' if s['executable'] else 'no'} | {s['entropy']:.4f} |"
        )
    lines.append("")

    lines.append("## Imports")
    lines.append("")
    if not imports:
        lines.append("No import directory found.")
    else:
        dx = [d for d in imports if d["category"] == "directx"]
        crt = [d for d in imports if d["category"] == "crt"]
        if dx:
            dx_list = ", ".join(f"`{d['dll']}`" for d in dx)
            lines.append(f"- **DirectX / Multimedia DLLs**: {dx_list}")
        if crt:
            crt_list = ", ".join(f"`{d['dll']}`" for d in crt)
            lines.append(f"- **CRT DLLs**: {crt_list}")
        if dx or crt:
            lines.append("")
        for d in imports:
            tag = f" [{d['category'].upper()}]" if d["category"] else ""
            lines.append(f"### `{d['dll']}`{tag} ({len(d['functions'])} imports)")
            for fn in d["functions"][:25]:
                lines.append(f"- `{fn['address']}` `{fn['name']}`")
            if len(d["functions"]) > 25:
                lines.append(f"- ... ({len(d['functions']) - 25} more)")
            lines.append("")

    if exports:
        lines.append("## Exports")
        lines.append("")
        lines.append("| Ordinal | VA | Name |")
        lines.append("|---------|----|------|")
        for ex in exports:
            lines.append(f"| {ex['ordinal']} | `{ex['va']}` | `{ex['name']}` |")
        lines.append("")

    by_kind: dict[str, int] = defaultdict(int)
    for f in functions:
        by_kind[f["kind"]] += 1

    lines.append("## Function Discovery")
    lines.append("")
    lines.append(f"- **Total functions**: {len(functions)}")
    for k in ("entry", "export", "game", "thunk"):
        lines.append(f"- **{k}**: {by_kind[k]}")
    lines.append("")

    if functions:
        lines.append("### Discovered Functions (first 40)")
        lines.append("")
        lines.append("| Address | Size | Kind | Section | Callers | Callees | Strings |")
        lines.append("|---------|------|------|---------|---------|---------|---------|")
        for f in functions[:40]:
            s_preview = ", ".join(repr(s) for s in f["strings"][:2]) if f["strings"] else ""
            lines.append(
                f"| `{f['address']}` | {f['size']} | {f['kind']} | `{f['section']}` | "
                f"{f['callers_count']} | {f['callees_count']} | {s_preview} |"
            )
        if len(functions) > 40:
            lines.append(f"\n_({len(functions) - 40} more functions omitted)_")
        lines.append("")

    lines.append("## Identity Probes (SHA-256, no raw bytes)")
    lines.append("")
    lines.append("| Address | Size | SHA-256 |")
    lines.append("|---------|------|---------|")
    for addr, size, sha in probes:
        lines.append(f"| `{addr}` | {size} | `{sha}` |")
    lines.append("")
    return "\n".join(lines)


def analyze_exe(
    exe_path: str | Path,
    write_build: bool = False,
    build_dir: str | Path = "build",
    report_path: str | Path | None = None,
    max_probes: int = 16,
    exclude_sections: Sequence[str] = (),
) -> dict[str, Any]:
    exe = Path(exe_path)
    raw_bytes = exe.read_bytes()
    pe = pefile.PE(data=raw_bytes)

    image_base = int(pe.OPTIONAL_HEADER.ImageBase)
    entry_rva = int(pe.OPTIONAL_HEADER.AddressOfEntryPoint)
    entry_va = image_base + entry_rva
    timestamp = int(pe.FILE_HEADER.TimeDateStamp)
    timestamp_utc = datetime.fromtimestamp(timestamp, tz=timezone.utc).isoformat()
    major_linker = int(pe.OPTIONAL_HEADER.MajorLinkerVersion)
    minor_linker = int(pe.OPTIONAL_HEADER.MinorLinkerVersion)
    linker_version = f"{major_linker}.{minor_linker}"
    subsystem = int(pe.OPTIONAL_HEADER.Subsystem)
    subsystem_name = SUBSYSTEM_NAMES.get(subsystem, f"SUBSYSTEM_{subsystem}")

    sections = _build_section_table(pe)
    excluded_lower = {name.lower() for name in exclude_sections}
    excluded_actual = [
        s["name"] for s in sections
        if s["executable"] and s["name"].lower() in excluded_lower
    ]
    exec_sections = [
        s for s in sections
        if s["executable"] and s["file_backed_size"] > 0 and s["name"].lower() not in excluded_lower
    ]
    imports, iat_map = _extract_imports(pe)
    iat_addrs = {int(k, 16) for k in iat_map}
    exports = _extract_exports(pe)
    export_vas = {ex["va_int"] for ex in exports}
    rich_header = _extract_rich_header(pe)
    fingerprint = _fingerprint_compiler(major_linker, minor_linker, raw_bytes)

    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.detail = True

    functions, func_bytes = _discover_functions(
        exec_sections=exec_sections,
        all_sections=sections,
        entry_va=entry_va,
        export_vas=export_vas,
        iat_addrs=iat_addrs,
        cs=cs,
    )

    probes = _select_probes(functions, func_bytes, max_probes)

    image_check = {
        "release": f"{exe.name} (analyzed)",
        "status": "verified",
        "image_base": _fmt_addr(image_base),
        "linker_version": linker_version,
        "detected_compiler": fingerprint["compiler"],
        "probes": probes,
    }
    if excluded_actual:
        image_check["excluded_sections"] = excluded_actual

    symbols = {
        "functions": {f["address"]: f["name"] for f in functions},
        "data": {},
        "imports": iat_map,
    }

    public_sections = [
        {k: v for k, v in sec.items() if k != "data"}
        for sec in sections
    ]

    result: dict[str, Any] = {
        "pe": {
            "filename": exe.name,
            "image_base": _fmt_addr(image_base),
            "entry_point": _fmt_addr(entry_va),
            "timestamp_raw": timestamp,
            "timestamp_utc": timestamp_utc,
            "linker_version": linker_version,
            "subsystem": subsystem,
            "subsystem_name": subsystem_name,
            "excluded_sections": excluded_actual,
        },
        "fingerprint": fingerprint,
        "sections": public_sections,
        "imports": imports,
        "exports": [{k: v for k, v in ex.items() if k != "va_int"} for ex in exports],
        "rich_header": rich_header,
        "image_check": image_check,
        "function_index": functions,
        "symbols": symbols,
    }

    if write_build:
        bdir = Path(build_dir)
        bdir.mkdir(parents=True, exist_ok=True)
        (bdir / "image_check.json").write_text(json.dumps(image_check, indent=2) + "\n", encoding="utf-8")
        (bdir / "function_index.json").write_text(json.dumps(functions, indent=2) + "\n", encoding="utf-8")
        (bdir / "symbols.json").write_text(json.dumps(symbols, indent=2) + "\n", encoding="utf-8")

    if report_path is not None:
        rpath = Path(report_path)
        rpath.parent.mkdir(parents=True, exist_ok=True)
        rpath.write_text(_render_report(result), encoding="utf-8")

    return result


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Analyze a PE32 executable for hexplore-decomp.")
    parser.add_argument("--exe", required=True, help="Path to target PE32 executable.")
    parser.add_argument("--write-build", action="store_true", help="Write build metadata JSON files.")
    parser.add_argument("--build-dir", default="build", help="Directory for build metadata JSON files.")
    parser.add_argument("--report", default="local/analysis_report.md", help="Output path for Markdown report.")
    parser.add_argument("--max-probes", type=int, default=16, help="Maximum number of SHA-256 identity probes.")
    parser.add_argument(
        "--exclude-section",
        action="append",
        default=[],
        help="Executable section name to exclude from function discovery (repeatable, case-insensitive).",
    )
    args = parser.parse_args(argv)

    result = analyze_exe(
        exe_path=args.exe,
        write_build=args.write_build,
        build_dir=args.build_dir,
        report_path=args.report,
        max_probes=args.max_probes,
        exclude_sections=args.exclude_section,
    )
    print(
        f"Analyzed {result['pe']['filename']}: "
        f"compiler={result['fingerprint']['compiler']} "
        f"linker={result['pe']['linker_version']} "
        f"functions={len(result['function_index'])} "
        f"probes={len(result['image_check']['probes'])}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
