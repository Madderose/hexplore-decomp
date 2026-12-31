"""x86 PE32 + i386 COFF object parser and relocation-normalized comparator."""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import struct
import sys
from typing import Any, Callable

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from function_spans import FunctionSpans, address_number

IMAGE_FILE_MACHINE_I386 = 0x14C
PE32_MAGIC = 0x10B

IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x00000080
IMAGE_SCN_LNK_NRELOC_OVFL = 0x01000000
IMAGE_SCN_MEM_WRITE = 0x80000000

IMAGE_REL_I386_DIR32 = 0x06
IMAGE_REL_I386_DIR32NB = 0x07
IMAGE_REL_I386_SECREL = 0x0B
IMAGE_REL_I386_REL32 = 0x14

IMAGE_SYM_CLASS_EXTERNAL = 2
IMAGE_SYM_CLASS_STATIC = 3
IMAGE_SYM_CLASS_LABEL = 6
IMAGE_SYM_CLASS_FUNCTION = 101

SUPPORTED_RELOCS = {
    IMAGE_REL_I386_DIR32,
    IMAGE_REL_I386_DIR32NB,
    IMAGE_REL_I386_SECREL,
    IMAGE_REL_I386_REL32,
}

LITERAL = re.compile(r"^(\$SG\d+$|\$T\d+$|\?\?_C@|__real@[0-9a-f]+$|__xmm@[0-9a-f]+$)")
RTTI_NAME = re.compile(r"^\?\?_R0")
COMPILER_TABLE = re.compile(r"^(\?\?_[78R]|__TI|__CT)")
SCALAR = re.compile(r"^(?:__real@([0-9a-f]{8}|[0-9a-f]{16})|__xmm@([0-9a-f]{32}))$")
SCALAR_SIZE = {8: 4, 16: 8, 32: 16}


def _decode_name(name_bytes: bytes, str_table: bytes) -> str:
    """Decode an 8-byte COFF short name or long string-table reference."""
    if name_bytes[:4] == b"\x00\x00\x00\x00":
        offset = struct.unpack_from("<I", name_bytes, 4)[0]
        if offset >= len(str_table):
            raise ValueError(f"COFF string table offset {offset} out of range")
        end = str_table.find(b"\x00", offset)
        if end == -1:
            end = len(str_table)
        return str_table[offset:end].decode("latin-1")
    return name_bytes.rstrip(b"\x00").decode("latin-1")


def _scalar_bytes(name: str) -> bytes | None:
    """Return little-endian raw bytes for an MSVC ``__real@`` / ``__xmm@`` symbol."""
    match = SCALAR.match(name)
    if not match:
        return None
    hex_digits = match.group(1) or match.group(2)
    expected = SCALAR_SIZE[len(hex_digits)]
    raw = bytes.fromhex(hex_digits)
    if len(raw) != expected:
        return None
    return raw[::-1]


class Coff:
    """Minimal i386 COFF object file parser."""

    def __init__(self, path: str | Path):
        self.path = Path(path)
        raw = self.path.read_bytes()
        if len(raw) < 20:
            raise ValueError(f"COFF file too short: {self.path}")

        machine, num_sections, _ts, sym_off, num_syms, opts, _chars = (
            struct.unpack_from("<HHIIIHH", raw, 0)
        )
        if machine != IMAGE_FILE_MACHINE_I386:
            raise ValueError(f"Unsupported COFF machine: 0x{machine:04x}")
        if opts != 0:
            raise ValueError(f"Unexpected COFF optional header size: {opts}")

        str_off = sym_off + num_syms * 18
        if sym_off and str_off + 4 <= len(raw):
            str_size = struct.unpack_from("<I", raw, str_off)[0]
            str_table = raw[str_off : str_off + str_size]
        else:
            str_table = b""

        # Sections are 1-indexed (index 0 is reserved as None).
        self.sections: list[dict[str, Any] | None] = [None]
        sec_table_off = 20
        for i in range(num_sections):
            entry_off = sec_table_off + i * 40
            if entry_off + 40 > len(raw):
                raise ValueError(f"Truncated COFF section header #{i + 1}")
            (
                name_bytes,
                _vsize,
                _vaddr,
                raw_size,
                raw_ptr,
                reloc_ptr,
                _linenum_ptr,
                num_relocs,
                _num_linenums,
                flags,
            ) = struct.unpack_from("<8sIIIIIIHHI", raw, entry_off)

            if flags & IMAGE_SCN_LNK_NRELOC_OVFL:
                raise ValueError(
                    f"Extended COFF relocation counts are not supported in section #{i + 1}"
                )

            name = _decode_name(name_bytes, str_table)
            if raw_ptr == 0 and (flags & IMAGE_SCN_CNT_UNINITIALIZED_DATA):
                sec_data = b"\x00" * raw_size
            elif raw_ptr == 0:
                sec_data = b""
            else:
                if raw_ptr + raw_size > len(raw):
                    raise ValueError(
                        f"Truncated COFF section data for {name!r} (#{i + 1})"
                    )
                sec_data = raw[raw_ptr : raw_ptr + raw_size]

            relocs: list[tuple[int, int, int]] = []
            for r in range(num_relocs):
                r_off = reloc_ptr + r * 10
                if r_off + 10 > len(raw):
                    raise ValueError(f"Truncated COFF relocation #{r} in {name!r}")
                offset, sym_idx, kind = struct.unpack_from("<IIH", raw, r_off)
                relocs.append((offset, sym_idx, kind))

            self.sections.append(
                {
                    "name": name,
                    "data": sec_data,
                    "flags": flags,
                    "relocs": relocs,
                }
            )

        self.symbols: list[dict[str, Any] | None] = []
        self.by_name: dict[str, dict[str, Any]] = {}
        idx = 0
        while idx < num_syms:
            s_off = sym_off + idx * 18
            if s_off + 18 > len(raw):
                raise ValueError(f"Truncated COFF symbol entry #{idx}")
            name_bytes, value, section, sym_type, storage, num_aux = (
                struct.unpack_from("<8sIhHBB", raw, s_off)
            )
            name = _decode_name(name_bytes, str_table)
            sym = {
                "value": value,
                "section": section,
                "type": sym_type,
                "storage": storage,
                "name": name,
            }
            self.symbols.append(sym)
            existing = self.by_name.get(name)
            if existing is None or (existing["section"] <= 0 and section > 0):
                self.by_name[name] = sym
            elif (
                existing["section"] == section
                and existing["storage"] != 2
                and storage == 2
            ):
                self.by_name[name] = sym

            for _ in range(num_aux):
                self.symbols.append(None)
            idx += 1 + num_aux

    def named(self, name: str) -> dict[str, Any] | None:
        """Look up a COFF symbol by name."""
        return self.by_name.get(name)


class Pe:
    """Minimal x86 PE32 executable reader."""

    def __init__(self, path: str | Path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        data = self.data
        if len(data) < 0x40 or data[:2] != b"MZ":
            raise ValueError(f"Not a valid PE/MZ file: {self.path}")

        pe_off = struct.unpack_from("<I", data, 0x3C)[0]
        if pe_off + 24 > len(data) or data[pe_off : pe_off + 4] != b"PE\x00\x00":
            raise ValueError(f"Missing PE signature in {self.path}")

        machine, num_sections, _ts, _sym_off, _num_syms, opt_size, _chars = (
            struct.unpack_from("<HHIIIHH", data, pe_off + 4)
        )
        if machine != IMAGE_FILE_MACHINE_I386:
            raise ValueError(f"Unsupported PE machine: 0x{machine:04x}")

        opt_off = pe_off + 24
        if opt_off + 32 > len(data) or opt_off + opt_size > len(data):
            raise ValueError(f"Truncated PE optional header in {self.path}")

        magic = struct.unpack_from("<H", data, opt_off)[0]
        if magic != PE32_MAGIC:
            raise ValueError(f"Unsupported PE optional header magic: 0x{magic:04x}")

        self.base: int = struct.unpack_from("<I", data, opt_off + 28)[0]
        self.sections: list[tuple[int, int, int, bytes]] = []
        self.names: list[str] = []
        self.flags: list[int] = []

        sec_off = opt_off + opt_size
        for i in range(num_sections):
            entry_off = sec_off + i * 40
            if entry_off + 40 > len(data):
                raise ValueError(f"Truncated PE section header #{i}")
            (
                name_bytes,
                virtual_size,
                rva,
                raw_size,
                raw_ptr,
                _reloc_ptr,
                _linenum_ptr,
                _num_relocs,
                _num_linenums,
                characteristics,
            ) = struct.unpack_from("<8sIIIIIIHHI", data, entry_off)

            if raw_ptr and raw_size:
                if raw_ptr + raw_size > len(data):
                    raise ValueError(f"Truncated PE section raw bytes #{i}")
                sec_raw = data[raw_ptr : raw_ptr + raw_size]
            else:
                sec_raw = b""

            self.sections.append((rva, virtual_size, raw_size, sec_raw))
            self.names.append(name_bytes.rstrip(b"\x00").decode("latin-1"))
            self.flags.append(characteristics)

    def read(self, address: int, size: int) -> bytes:
        """Read ``size`` file-backed bytes at virtual ``address``."""
        if size < 0:
            raise ValueError(f"Negative read size: {size}")
        rva = address - self.base
        for start, virtual_size, raw_size, raw in self.sections:
            file_span = min(virtual_size, raw_size) if virtual_size else raw_size
            file_span = min(file_span, len(raw))
            if start <= rva and rva + size <= start + file_span:
                offset = rva - start
                return raw[offset : offset + size]
        raise ValueError(
            f"Address 0x{address:08x} (+{size}) outside file-backed PE bytes"
        )

    def read_data(self, address: int, size: int) -> bytes:
        """Read ``size`` bytes at virtual ``address``, zero-filling BSS tail."""
        if size < 0:
            raise ValueError(f"Negative read size: {size}")
        rva = address - self.base
        for start, virtual_size, raw_size, raw in self.sections:
            total_span = max(virtual_size, raw_size)
            if start <= rva and rva + size <= start + total_span:
                offset = rva - start
                end = offset + size
                raw_len = len(raw)
                if end <= raw_len:
                    return raw[offset:end]
                if offset >= raw_len:
                    return b"\x00" * size
                return raw[offset:raw_len] + b"\x00" * (end - raw_len)
        raise ValueError(f"Address 0x{address:08x} (+{size}) outside PE sections")

    def writable(self, address: int) -> bool:
        """Return True if virtual ``address`` falls in a writable section."""
        rva = address - self.base
        for (start, virtual_size, raw_size, _raw), flags in zip(
            self.sections, self.flags
        ):
            if start <= rva < start + max(virtual_size, raw_size):
                return bool(flags & IMAGE_SCN_MEM_WRITE)
        raise ValueError(f"Address 0x{address:08x} not in any PE section")

    def tls_start(self) -> int:
        """Return the virtual start address of the ``.tls`` section."""
        for (start, _vsize, _rsize, _raw), name in zip(self.sections, self.names):
            if name == ".tls":
                return self.base + start
        raise ValueError("PE image does not contain a .tls section")

    def secrel(self, address: int) -> int:
        """Return the section-relative offset of ``address`` within ``.tls``."""
        return address - self.tls_start()


def _symbol_extent(coff: Coff, symbol: dict[str, Any]) -> tuple[int, int]:
    """Return ``(start, end)`` byte range of a defined COFF symbol inside its section."""
    sec_idx = symbol["section"]
    sec = coff.sections[sec_idx]
    if sec is None:
        return (0, 0)
    sec_data = sec["data"]
    start = symbol["value"]

    scalar = _scalar_bytes(symbol["name"])
    if scalar is not None and start + len(scalar) <= len(sec_data):
        return (start, start + len(scalar))

    end = len(sec_data)
    for other in coff.symbols:
        if other is None:
            continue
        if other["storage"] in (IMAGE_SYM_CLASS_LABEL, IMAGE_SYM_CLASS_FUNCTION):
            continue
        if other["storage"] == IMAGE_SYM_CLASS_STATIC and other["name"].startswith("$L"):
            continue
        if other["section"] == sec_idx and start < other["value"] < end:
            end = other["value"]
    return (start, end)


def own_data(
    coff: Coff, symbol: dict[str, Any]
) -> tuple[bytes, list[tuple[int, int, int]]] | None:
    """Extract a defined COFF symbol's bytes and adjusted relocations."""
    if symbol is None or symbol["section"] <= 0:
        scalar = _scalar_bytes(symbol["name"]) if symbol else None
        if scalar is not None:
            return (scalar, [])
        return None

    sec_idx = symbol["section"]
    if sec_idx >= len(coff.sections) or coff.sections[sec_idx] is None:
        return None

    sec = coff.sections[sec_idx]
    start, end = _symbol_extent(coff, symbol)
    data = sec["data"][start:end]
    relocs = [
        (r_off - start, sym_idx, kind)
        for r_off, sym_idx, kind in sec["relocs"]
        if start <= r_off < end
    ]
    return (data, relocs)


def data_differs(
    pe: Pe,
    own: bytes | tuple[bytes, list[tuple[int, int, int]]],
    at: int,
) -> bool:
    """Return True if non-relocated bytes of ``own`` differ from ``pe`` at ``at``."""
    if isinstance(own, tuple):
        data, relocs = own
        reloc_bytes: set[int] = set()
        for rel_off, _sym_idx, _kind in relocs:
            for b in range(rel_off, rel_off + 4):
                reloc_bytes.add(b)
    else:
        data = own
        reloc_bytes = set()

    try:
        orig = pe.read_data(at, len(data))
    except ValueError:
        return True

    for i in range(len(data)):
        if i not in reloc_bytes and data[i] != orig[i]:
            return True
    return False


def check_data(
    coff: Coff,
    pe: Pe,
    symbol: str | dict[str, Any],
    at: int,
    resolve: Callable[[str], int | None],
) -> list[str]:
    """Validate a compiled data symbol's bytes and relocations against ``pe``."""
    sym = coff.named(symbol) if isinstance(symbol, str) else symbol
    if sym is None:
        return []
    name = sym["name"]
    own = own_data(coff, sym)
    if own is None:
        return []

    data, relocs = own
    issues: list[str] = []
    try:
        orig = pe.read_data(at, len(data))
    except ValueError as exc:
        return [f"{name} at 0x{at:08x}: {exc}"]

    reloc_bytes: set[int] = set()
    for rel_off, _sym_idx, _kind in relocs:
        for b in range(rel_off, rel_off + 4):
            reloc_bytes.add(b)

    for i in range(len(data)):
        if i not in reloc_bytes and data[i] != orig[i]:
            issues.append(
                f"{name} data mismatch at +0x{i:x}: "
                f"compiled 0x{data[i]:02x} != original 0x{orig[i]:02x}"
            )
            break

    for rel_off, target_idx, kind in relocs:
        if rel_off + 4 > len(data):
            issues.append(f"{name} relocation at +0x{rel_off:x} crosses symbol end")
            continue
        if target_idx >= len(coff.symbols) or coff.symbols[target_idx] is None:
            issues.append(f"{name} relocation at +0x{rel_off:x} has invalid symbol")
            continue
        target_sym = coff.symbols[target_idx]
        t_name = target_sym["name"]
        target_addr = resolve(t_name)
        if target_addr is None:
            continue

        orig_word = struct.unpack_from("<I", orig, rel_off)[0]
        if kind == IMAGE_REL_I386_DIR32:
            addend = struct.unpack_from("<I", data, rel_off)[0]
            expected = (target_addr + addend) & 0xFFFFFFFF
        elif kind == IMAGE_REL_I386_DIR32NB:
            addend = struct.unpack_from("<I", data, rel_off)[0]
            expected = ((target_addr - pe.base) + addend) & 0xFFFFFFFF
        elif kind == IMAGE_REL_I386_SECREL:
            addend = struct.unpack_from("<I", data, rel_off)[0]
            try:
                expected = (pe.secrel(target_addr) + addend) & 0xFFFFFFFF
            except ValueError as exc:
                issues.append(f"{name} SECREL at +0x{rel_off:x}: {exc}")
                continue
        elif kind == IMAGE_REL_I386_REL32:
            addend = struct.unpack_from("<i", data, rel_off)[0]
            expected = (target_addr - (at + rel_off + 4) + addend) & 0xFFFFFFFF
        else:
            issues.append(
                f"{name} unsupported relocation kind 0x{kind:02x} at +0x{rel_off:x}"
            )
            continue

        if expected != orig_word:
            issues.append(
                f"{name} relocation mismatch at +0x{rel_off:x} ({t_name}): "
                f"expected 0x{expected:08x}, original has 0x{orig_word:08x}"
            )

    return issues


def _normalize_manifest(manifest: list[dict[str, Any]] | dict[str, Any]) -> list[dict[str, Any]]:
    if isinstance(manifest, list):
        return manifest
    if isinstance(manifest, dict):
        if "functions" in manifest and isinstance(manifest["functions"], list):
            return manifest["functions"]
        if "bindings" in manifest and isinstance(manifest["bindings"], list):
            return manifest["bindings"]
        return [{"address": k, "symbol": v} for k, v in manifest.items()]
    raise ValueError(f"Unsupported manifest type: {type(manifest).__name__}")


def compare(
    coff: Coff,
    pe: Pe,
    manifest: list[dict[str, Any]] | dict[str, Any],
    spans: FunctionSpans | None = None,
    names: dict[str, int] | None = None,
) -> list[dict[str, Any]]:
    """Compare compiled COFF functions against a target PE executable."""
    entries = _normalize_manifest(manifest)

    addr_map: dict[str, int] = {}
    if isinstance(manifest, dict) and isinstance(manifest.get("symbols"), dict):
        for k, v in manifest["symbols"].items():
            addr_map[k] = address_number(v)
    if names:
        for k, v in names.items():
            addr_map[k] = address_number(v)

    for entry in entries:
        addr = address_number(entry["address"])
        addr_map[entry["symbol"]] = addr
        for alias in entry.get("fold_aliases") or []:
            if isinstance(alias, str):
                addr_map[alias] = addr

    def resolve(symbol_name: str) -> int | None:
        return addr_map.get(symbol_name)

    reports: list[dict[str, Any]] = []
    for entry in entries:
        addr = address_number(entry["address"])
        sym_name = entry["symbol"]
        fold_aliases = list(entry.get("fold_aliases") or [])

        report: dict[str, Any] = {
            "address": f"0x{addr:08x}",
            "symbol": sym_name,
            "size": 0,
            "compiled_extent": 0,
            "verdict": "wip",
            "errors": [],
            "byte_differences": [],
            "relocations": [],
            "fold_aliases": fold_aliases,
            "warnings": [],
        }

        sym = coff.named(sym_name)
        if sym is None or sym["section"] <= 0:
            report["errors"].append(f"Symbol {sym_name!r} not defined in object file")
            reports.append(report)
            continue

        sec = coff.sections[sym["section"]]
        if sec is None:
            report["errors"].append(f"Invalid section for symbol {sym_name!r}")
            reports.append(report)
            continue

        start, end = _symbol_extent(coff, sym)
        compiled_raw = sec["data"][start:end]
        report["compiled_extent"] = len(compiled_raw)

        func_relocs = [
            (r_off - start, sym_idx, kind)
            for r_off, sym_idx, kind in sec["relocs"]
            if start <= r_off < end
        ]
        max_reloc_end = max((r_off + 4 for r_off, _, _ in func_relocs), default=0)
        trim_end = len(compiled_raw)
        while trim_end > max_reloc_end and compiled_raw[trim_end - 1] in (0xCC, 0x90):
            trim_end -= 1
        compiled_trimmed = compiled_raw[:trim_end]

        if spans is not None:
            try:
                target_size = spans.size(addr)
            except ValueError as exc:
                report["errors"].append(str(exc))
                reports.append(report)
                continue
        elif entry.get("size") is not None:
            target_size = int(entry["size"])
        else:
            target_size = len(compiled_trimmed)

        report["size"] = target_size
        if len(compiled_trimmed) != target_size:
            report["errors"].append(
                f"Size mismatch: compiled {len(compiled_trimmed)} bytes, "
                f"expected {target_size} bytes"
            )

        try:
            orig = pe.read(addr, target_size)
        except ValueError as exc:
            report["errors"].append(str(exc))
            reports.append(report)
            continue

        cmp_len = min(len(compiled_trimmed), target_size)
        reloc_bytes: set[int] = set()

        for rel_off, sym_idx, kind in func_relocs:
            if rel_off >= cmp_len:
                continue
            if kind not in SUPPORTED_RELOCS:
                report["errors"].append(
                    f"Unsupported relocation kind 0x{kind:02x} at +0x{rel_off:x}"
                )
                continue
            if rel_off + 4 > cmp_len:
                report["errors"].append(
                    f"Relocation at +0x{rel_off:x} crosses function boundary ({cmp_len})"
                )
                continue
            if sym_idx >= len(coff.symbols) or coff.symbols[sym_idx] is None:
                report["errors"].append(
                    f"Relocation at +0x{rel_off:x} references invalid symbol index {sym_idx}"
                )
                continue

            for b in range(rel_off, rel_off + 4):
                reloc_bytes.add(b)

            target_sym = coff.symbols[sym_idx]
            t_name = target_sym["name"]
            orig_word = struct.unpack_from("<I", orig, rel_off)[0]
            addend_u = struct.unpack_from("<I", compiled_trimmed, rel_off)[0]
            addend_s = struct.unpack_from("<i", compiled_trimmed, rel_off)[0]
            bound = resolve(t_name)
            local_target_addr: int | None = None
            if (
                bound is None
                and target_sym["section"] == sym["section"]
                and start <= target_sym["value"] < end
            ):
                local_target_addr = (addr + (target_sym["value"] - start)) & 0xFFFFFFFF
            eff_bound = bound if bound is not None else local_target_addr
            reloc_ok = False
            resolved_str: str | None = (
                f"0x{eff_bound:08x}" if eff_bound is not None else None
            )

            if kind == IMAGE_REL_I386_REL32:
                orig_s = struct.unpack_from("<i", orig, rel_off)[0]
                orig_target = (addr + rel_off + 4 + orig_s) & 0xFFFFFFFF
                implied_target = (orig_target - addend_s) & 0xFFFFFFFF
                if eff_bound is None:
                    report["errors"].append(
                        f"Unresolved REL32 target {t_name!r} at +0x{rel_off:x} "
                        f"(original targets 0x{implied_target:08x})"
                    )
                else:
                    expected_word = (
                        eff_bound - (addr + rel_off + 4) + addend_s
                    ) & 0xFFFFFFFF
                    if expected_word == orig_word:
                        reloc_ok = True
                    else:
                        report["errors"].append(
                            f"REL32 mismatch at +0x{rel_off:x} ({t_name}): "
                            f"expected 0x{eff_bound:08x}, original targets 0x{implied_target:08x}"
                        )

            elif kind == IMAGE_REL_I386_DIR32:
                implied_addr = (orig_word - addend_u) & 0xFFFFFFFF
                if eff_bound is not None:
                    expected_word = (eff_bound + addend_u) & 0xFFFFFFFF
                    if expected_word == orig_word:
                        reloc_ok = True
                        if bound is not None and target_sym["section"] > 0:
                            report["warnings"].extend(
                                check_data(coff, pe, target_sym, bound, resolve)
                            )
                    else:
                        report["errors"].append(
                            f"DIR32 mismatch at +0x{rel_off:x} ({t_name}): "
                            f"expected 0x{eff_bound:08x}, original has 0x{implied_addr:08x}"
                        )
                elif LITERAL.match(t_name):
                    own = own_data(coff, target_sym)
                    if own is None:
                        report["errors"].append(
                            f"Unresolved DIR32 literal {t_name!r} at +0x{rel_off:x}"
                        )
                    elif data_differs(pe, own, implied_addr):
                        report["errors"].append(
                            f"Literal content mismatch for {t_name!r} at 0x{implied_addr:08x}"
                        )
                    else:
                        reloc_ok = True
                        resolved_str = f"0x{implied_addr:08x}"
                else:
                    report["errors"].append(
                        f"Unresolved DIR32 target {t_name!r} at +0x{rel_off:x} "
                        f"(original has 0x{implied_addr:08x})"
                    )

            elif kind == IMAGE_REL_I386_DIR32NB:
                implied_rva = (orig_word - addend_u) & 0xFFFFFFFF
                if eff_bound is None:
                    report["errors"].append(
                        f"Unresolved DIR32NB target {t_name!r} at +0x{rel_off:x} "
                        f"(original RVA 0x{implied_rva:08x})"
                    )
                else:
                    expected_word = ((eff_bound - pe.base) + addend_u) & 0xFFFFFFFF
                    if expected_word == orig_word:
                        reloc_ok = True
                    else:
                        report["errors"].append(
                            f"DIR32NB mismatch at +0x{rel_off:x} ({t_name}): "
                            f"expected RVA 0x{(eff_bound - pe.base) & 0xFFFFFFFF:08x}, "
                            f"original has 0x{implied_rva:08x}"
                        )

            elif kind == IMAGE_REL_I386_SECREL:
                if bound is None:
                    report["errors"].append(
                        f"Unresolved SECREL target {t_name!r} at +0x{rel_off:x}"
                    )
                else:
                    try:
                        expected_word = (pe.secrel(bound) + addend_u) & 0xFFFFFFFF
                    except ValueError as exc:
                        report["errors"].append(
                            f"SECREL error at +0x{rel_off:x} ({t_name}): {exc}"
                        )
                    else:
                        if expected_word == orig_word:
                            reloc_ok = True
                        else:
                            report["errors"].append(
                                f"SECREL mismatch at +0x{rel_off:x} ({t_name}): "
                                f"expected 0x{expected_word:08x}, original has 0x{orig_word:08x}"
                            )

            report["relocations"].append(
                {
                    "offset": rel_off,
                    "kind": kind,
                    "symbol": t_name,
                    "original": f"0x{orig_word:08x}",
                    "resolved": resolved_str,
                    "status": "match" if reloc_ok else "mismatch",
                }
            )

        for i in range(cmp_len):
            if i not in reloc_bytes and compiled_trimmed[i] != orig[i]:
                report["byte_differences"].append(
                    {
                        "offset": i,
                        "compiled": f"0x{compiled_trimmed[i]:02x}",
                        "original": f"0x{orig[i]:02x}",
                    }
                )

        if not report["errors"] and not report["byte_differences"]:
            report["verdict"] = "match"

        reports.append(report)

    return reports


def format_instruction_diff(
    original_bytes: bytes,
    compiled_bytes: bytes,
    base_address: int = 0,
) -> str:
    """Format a side-by-side x86 disassembly diff marking differences with ``!``."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    orig_lines = [
        f"{insn.address:08x}: {insn.bytes.hex():<16} {insn.mnemonic} {insn.op_str}".rstrip()
        for insn in md.disasm(original_bytes, base_address)
    ]
    comp_lines = [
        f"{insn.address:08x}: {insn.bytes.hex():<16} {insn.mnemonic} {insn.op_str}".rstrip()
        for insn in md.disasm(compiled_bytes, base_address)
    ]

    count = max(len(orig_lines), len(comp_lines))
    left_w = max([len("original"), *(len(line) for line in orig_lines)])
    right_w = max([len("yours"), *(len(line) for line in comp_lines)])

    out = [
        f"  {'original':<{left_w}} | yours",
        f"  {'-' * left_w}-+-{'-' * right_w}",
    ]
    for i in range(count):
        left = orig_lines[i] if i < len(orig_lines) else ""
        right = comp_lines[i] if i < len(comp_lines) else ""
        marker = " " if left == right else "!"
        out.append(f"{marker} {left:<{left_w}} | {right}")
    return "\n".join(out)


def _main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Compare COFF object against PE32 executable.")
    parser.add_argument("--obj", required=True, help="Path to compiled COFF .obj file")
    parser.add_argument("--exe", required=True, help="Path to target PE32 executable")
    parser.add_argument("--manifest", required=True, help="Path to manifest JSON")
    parser.add_argument("--report", help="Optional output path for JSON report")
    parser.add_argument("--function-index", help="Optional path to function_index.json")
    parser.add_argument(
        "--summary",
        action="store_true",
        help="Print match summary only (never emits raw executable bytes)",
    )
    args = parser.parse_args(argv)

    coff = Coff(args.obj)
    pe = Pe(args.exe)
    manifest = json.loads(Path(args.manifest).read_text(encoding="utf-8"))
    spans = (
        FunctionSpans.from_index(pe, args.function_index)
        if args.function_index
        else None
    )

    reports = compare(coff, pe, manifest, spans=spans)
    matched = sum(1 for r in reports if r["verdict"] == "match")
    total = len(reports)
    matched_bytes = sum(r["size"] for r in reports if r["verdict"] == "match")
    total_bytes = sum(r["size"] for r in reports)

    if args.report:
        Path(args.report).write_text(json.dumps(reports, indent=2) + "\n", encoding="utf-8")

    if args.summary:
        print(
            f"matched {matched}/{total} functions "
            f"({matched_bytes}/{total_bytes} bytes)"
        )
    else:
        for r in reports:
            print(f"{r['verdict']:>5}  {r['address']}  {r['symbol']}  ({r['size']} bytes)")
            for err in r["errors"]:
                print(f"       error: {err}")
            if r["byte_differences"]:
                print(f"       byte_differences: {len(r['byte_differences'])}")
            for warn in r["warnings"]:
                print(f"       warning: {warn}")

    return 0 if all(r["verdict"] == "match" for r in reports) else 1


if __name__ == "__main__":
    sys.exit(_main())
