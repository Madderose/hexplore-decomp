"""Unit tests for the core PE32/COFF matcher harness using synthetic binaries."""

from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

import pytest

import compiler
from build_and_match import image_ok, recipe_names
from compare import (
    IMAGE_REL_I386_DIR32,
    IMAGE_REL_I386_DIR32NB,
    IMAGE_REL_I386_REL32,
    IMAGE_REL_I386_SECREL,
    IMAGE_SCN_CNT_UNINITIALIZED_DATA,
    IMAGE_SCN_LNK_NRELOC_OVFL,
    IMAGE_SCN_MEM_WRITE,
    IMAGE_SYM_CLASS_EXTERNAL,
    IMAGE_SYM_CLASS_LABEL,
    IMAGE_SYM_CLASS_STATIC,
    Coff,
    Pe,
    compare,
    format_instruction_diff,
)
from function_spans import SIZE_BASIS, FunctionSpans, address_number


def _pack_coff_name(name: str, str_table: bytearray) -> bytes:
    encoded = name.encode("latin-1")
    if len(encoded) <= 8:
        return encoded.ljust(8, b"\x00")
    offset = len(str_table)
    str_table.extend(encoded + b"\x00")
    return struct.pack("<II", 0, offset)


def build_coff(
    path: Path,
    sections: list[dict],
    symbols: list[dict],
) -> Path:
    """Build a synthetic i386 COFF object file on disk."""
    str_table = bytearray(4)  # length patched at end

    header_size = 20 + 40 * len(sections)
    cursor = header_size
    sec_headers = bytearray()
    sec_bodies = bytearray()

    for sec in sections:
        name_bytes = _pack_coff_name(sec["name"], str_table)
        data = sec.get("data", b"")
        relocs = sec.get("relocs", [])
        flags = sec.get("flags", 0)
        is_bss = bool(flags & IMAGE_SCN_CNT_UNINITIALIZED_DATA) and not data

        if is_bss:
            raw_ptr = 0
            raw_size = sec.get("raw_size", 0)
        elif data:
            raw_ptr = cursor
            raw_size = len(data)
            sec_bodies.extend(data)
            cursor += raw_size
        else:
            raw_ptr = 0
            raw_size = 0

        if relocs:
            reloc_ptr = cursor
            for offset, sym_idx, kind in relocs:
                sec_bodies.extend(struct.pack("<IIH", offset, sym_idx, kind))
            cursor += 10 * len(relocs)
        else:
            reloc_ptr = 0

        sec_headers.extend(
            struct.pack(
                "<8sIIIIIIHHI",
                name_bytes,
                0,
                0,
                raw_size,
                raw_ptr,
                reloc_ptr,
                0,
                len(relocs),
                0,
                flags,
            )
        )

    sym_table_off = cursor
    sym_table = bytearray()
    for sym in symbols:
        name_bytes = _pack_coff_name(sym["name"], str_table)
        sym_table.extend(
            struct.pack(
                "<8sIhHBB",
                name_bytes,
                sym.get("value", 0),
                sym.get("section", 0),
                sym.get("type", 0),
                sym.get("storage", 2),
                sym.get("num_aux", 0),
            )
        )

    struct.pack_into("<I", str_table, 0, len(str_table))
    coff_header = struct.pack(
        "<HHIIIHH",
        0x14C,
        len(sections),
        0,
        sym_table_off,
        len(symbols),
        0,
        0,
    )
    path.write_bytes(coff_header + sec_headers + sec_bodies + sym_table + str_table)
    return path


def build_pe(
    path: Path,
    sections: list[dict],
    base: int = 0x00400000,
) -> Path:
    """Build a synthetic x86 PE32 executable on disk."""
    pe_off = 0x40
    opt_size = 0xE0
    sec_table_off = pe_off + 24 + opt_size
    headers_size = sec_table_off + 40 * len(sections)
    cursor = (headers_size + 0x1FF) & ~0x1FF

    dos = bytearray(pe_off)
    dos[:2] = b"MZ"
    struct.pack_into("<I", dos, 0x3C, pe_off)

    coff_hdr = struct.pack("<HHIIIHH", 0x14C, len(sections), 0, 0, 0, opt_size, 0x0102)
    opt_hdr = bytearray(opt_size)
    struct.pack_into("<H", opt_hdr, 0, 0x10B)
    struct.pack_into("<I", opt_hdr, 28, base)

    sec_hdrs = bytearray()
    bodies = bytearray()
    padding_after_headers = cursor - headers_size
    bodies.extend(b"\x00" * padding_after_headers)

    for sec in sections:
        name_bytes = sec["name"].encode("latin-1")[:8].ljust(8, b"\x00")
        raw = sec.get("raw", b"")
        rva = sec["rva"]
        virtual_size = sec.get("virtual_size", len(raw))
        raw_size = sec.get("raw_size", len(raw))
        flags = sec.get("flags", 0x60000020)
        raw_ptr = cursor if raw else 0

        if raw:
            bodies.extend(raw)
            cursor += len(raw)

        sec_hdrs.extend(
            struct.pack(
                "<8sIIIIIIHHI",
                name_bytes,
                virtual_size,
                rva,
                raw_size,
                raw_ptr,
                0,
                0,
                0,
                0,
                flags,
            )
        )

    path.write_bytes(dos + b"PE\x00\x00" + coff_hdr + opt_hdr + sec_hdrs + bodies)
    return path


def test_exact_match(tmp_path: Path) -> None:
    code = b"\x55\x8b\xec\xb8\x2a\x00\x00\x00\x5d\xc3"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": code}],
    )
    obj_path = build_coff(
        tmp_path / "unit.obj",
        [{"name": ".text", "data": code}],
        [{"name": "_answer", "value": 0, "section": 1}],
    )
    results = compare(
        Coff(obj_path),
        Pe(pe_path),
        [{"address": "0x00401000", "symbol": "_answer", "size": len(code)}],
    )
    assert len(results) == 1
    assert results[0]["verdict"] == "match"
    assert results[0]["errors"] == []
    assert results[0]["byte_differences"] == []


def test_rel32_call_match_and_mismatch(tmp_path: Path) -> None:
    caller_addr = 0x00401000
    callee_addr = 0x00401020
    # E8 rel32; C3 (rel32 at offset +1, next insn at +5 -> callee - (caller + 5))
    rel = callee_addr - (caller_addr + 5)
    pe_code = b"\xe8" + struct.pack("<i", rel) + b"\xc3"
    obj_code = b"\xe8\x00\x00\x00\x00\xc3"

    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": pe_code}],
    )
    obj_path = build_coff(
        tmp_path / "unit.obj",
        [{"name": ".text", "data": obj_code, "relocs": [(1, 1, IMAGE_REL_I386_REL32)]}],
        [
            {"name": "_caller", "value": 0, "section": 1},
            {"name": "_callee", "value": 0, "section": 0},
        ],
    )

    ok = compare(
        Coff(obj_path),
        Pe(pe_path),
        [{"address": caller_addr, "symbol": "_caller", "size": len(pe_code)}],
        names={"_callee": callee_addr},
    )
    assert ok[0]["verdict"] == "match"
    assert ok[0]["relocations"][0]["status"] == "match"

    bad = compare(
        Coff(obj_path),
        Pe(pe_path),
        [{"address": caller_addr, "symbol": "_caller", "size": len(pe_code)}],
        names={"_callee": callee_addr + 0x10},
    )
    assert bad[0]["verdict"] == "wip"
    assert bad[0]["relocations"][0]["status"] == "mismatch"
    assert any("REL32 mismatch" in err for err in bad[0]["errors"])


def test_dir32_global_match_and_mismatch(tmp_path: Path) -> None:
    global_addr = 0x00402000
    pe_code = b"\xa1" + struct.pack("<I", global_addr) + b"\xc3"
    obj_code = b"\xa1\x00\x00\x00\x00\xc3"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": pe_code},
            {
                "name": ".data",
                "rva": 0x2000,
                "raw": struct.pack("<I", 99),
                "flags": IMAGE_SCN_MEM_WRITE,
            },
        ],
    )
    obj_path = build_coff(
        tmp_path / "unit.obj",
        [
            {"name": ".text", "data": obj_code, "relocs": [(1, 1, IMAGE_REL_I386_DIR32)]},
            {"name": ".data", "data": struct.pack("<I", 99)},
        ],
        [
            {"name": "_get_g", "value": 0, "section": 1},
            {"name": "_g_val", "value": 0, "section": 2},
        ],
    )

    pe = Pe(pe_path)
    assert pe.writable(global_addr) is True
    assert pe.writable(0x00401000) is False

    ok = compare(
        Coff(obj_path),
        pe,
        [{"address": 0x00401000, "symbol": "_get_g", "size": len(pe_code)}],
        names={"_g_val": global_addr},
    )
    assert ok[0]["verdict"] == "match"
    assert ok[0]["warnings"] == []

    bad = compare(
        Coff(obj_path),
        pe,
        [{"address": 0x00401000, "symbol": "_get_g", "size": len(pe_code)}],
        names={"_g_val": global_addr + 4},
    )
    assert bad[0]["verdict"] == "wip"
    assert any("DIR32 mismatch" in err for err in bad[0]["errors"])


def test_string_and_float_literals_match_and_mismatch(tmp_path: Path) -> None:
    str_addr = 0x00402000
    flt_addr = 0x00402010
    msg = b"Hexplore\x00"
    flt = struct.pack("<f", 1.5)
    rdata = msg.ljust(0x10, b"\x00") + flt

    pe_code = (
        b"\x68" + struct.pack("<I", str_addr)
        + b"\xd9\x05" + struct.pack("<I", flt_addr)
        + b"\xc3"
    )
    obj_code = b"\x68\x00\x00\x00\x00\xd9\x05\x00\x00\x00\x00\xc3"

    pe_path = build_pe(
        tmp_path / "game.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": pe_code},
            {"name": ".rdata", "rva": 0x2000, "raw": rdata, "flags": 0x40000040},
        ],
    )
    obj_ok = build_coff(
        tmp_path / "ok.obj",
        [
            {
                "name": ".text",
                "data": obj_code,
                "relocs": [
                    (1, 1, IMAGE_REL_I386_DIR32),
                    (7, 2, IMAGE_REL_I386_DIR32),
                ],
            },
            {"name": ".rdata", "data": msg},
            {"name": ".rdata", "data": flt},
        ],
        [
            {"name": "_fn", "value": 0, "section": 1},
            {"name": "??_C@_08ABCD@Hexplore?$AA@", "value": 0, "section": 2},
            {"name": "__real@3fc00000", "value": 0, "section": 3},
        ],
    )
    res_ok = compare(
        Coff(obj_ok),
        Pe(pe_path),
        [{"address": 0x00401000, "symbol": "_fn", "size": len(pe_code)}],
    )
    assert res_ok[0]["verdict"] == "match"

    obj_bad = build_coff(
        tmp_path / "bad.obj",
        [
            {
                "name": ".text",
                "data": obj_code,
                "relocs": [
                    (1, 1, IMAGE_REL_I386_DIR32),
                    (7, 2, IMAGE_REL_I386_DIR32),
                ],
            },
            {"name": ".rdata", "data": b"Mismatch\x00"},
            {"name": ".rdata", "data": struct.pack("<f", 2.5)},
        ],
        [
            {"name": "_fn", "value": 0, "section": 1},
            {"name": "$SG123", "value": 0, "section": 2},
            {"name": "__real@40200000", "value": 0, "section": 3},
        ],
    )
    res_bad = compare(
        Coff(obj_bad),
        Pe(pe_path),
        [{"address": 0x00401000, "symbol": "_fn", "size": len(pe_code)}],
    )
    assert res_bad[0]["verdict"] == "wip"
    assert len(res_bad[0]["errors"]) == 2
    assert all("Literal content mismatch" in e for e in res_bad[0]["errors"])


def test_virtual_size_bss_zero_fill(tmp_path: Path) -> None:
    pe_path = build_pe(
        tmp_path / "game.exe",
        [
            {
                "name": ".data",
                "rva": 0x2000,
                "raw": b"\x01\x02\x03\x04",
                "virtual_size": 0x20,
                "raw_size": 4,
                "flags": IMAGE_SCN_MEM_WRITE,
            }
        ],
    )
    pe = Pe(pe_path)
    assert pe.read(0x00402000, 4) == b"\x01\x02\x03\x04"
    with pytest.raises(ValueError):
        pe.read(0x00402000, 8)
    assert pe.read_data(0x00402000, 8) == b"\x01\x02\x03\x04\x00\x00\x00\x00"
    assert pe.read_data(0x00402010, 4) == b"\x00\x00\x00\x00"


def test_function_spans_strips_padding(tmp_path: Path) -> None:
    assert "0xCC/0x90" in SIZE_BASIS
    assert address_number("0x00401000") == 0x00401000
    assert address_number(0x00401000) == 0x00401000

    # fn1 (4 bytes) + CC CC, fn2 (3 bytes) + 90 90, all_pad (CC CC)
    text = b"\x55\x8b\xec\xc3\xcc\xcc\x33\xc0\xc3\x90\x90\xcc\xcc"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": text}],
    )
    index_path = tmp_path / "function_index.json"
    index_path.write_text(
        json.dumps(
            [
                {"address": "0x00401000"},
                {"address": "0x00401006"},
                {"address": "0x0040100b"},
            ]
        ),
        encoding="utf-8",
    )
    spans = FunctionSpans.from_index(Pe(pe_path), index_path)
    assert spans.size(0x00401000) == 4
    assert spans.size("0x00401006") == 3
    with pytest.raises(ValueError, match="padding"):
        spans.size(0x0040100B)
    with pytest.raises(ValueError, match="not found"):
        spans.size(0x00401099)


def test_dir32nb_secrel_and_extended_reloc_rejected(tmp_path: Path) -> None:
    pe_code = (
        b"\xb8" + struct.pack("<I", 0x2000)
        + b"\xba" + struct.pack("<I", 0x0004)
        + b"\xc3"
    )
    obj_code = b"\xb8\x00\x00\x00\x00\xba\x00\x00\x00\x00\xc3"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": pe_code},
            {"name": ".rdata", "rva": 0x2000, "raw": b"\x00" * 8},
            {"name": ".tls", "rva": 0x3000, "raw": b"\x00" * 16},
        ],
    )
    obj_path = build_coff(
        tmp_path / "relocs.obj",
        [
            {
                "name": ".text",
                "data": obj_code,
                "relocs": [
                    (1, 1, IMAGE_REL_I386_DIR32NB),
                    (6, 2, IMAGE_REL_I386_SECREL),
                ],
            }
        ],
        [
            {"name": "_fn", "value": 0, "section": 1},
            {"name": "_tbl", "value": 0, "section": 0},
            {"name": "_tls_slot", "value": 0, "section": 0},
        ],
    )
    res = compare(
        Coff(obj_path),
        Pe(pe_path),
        [{"address": 0x00401000, "symbol": "_fn", "size": len(pe_code)}],
        names={"_tbl": 0x00402000, "_tls_slot": 0x00403004},
    )
    assert res[0]["verdict"] == "match"

    ovfl_obj = build_coff(
        tmp_path / "ovfl.obj",
        [{"name": ".text", "data": b"\xc3", "flags": IMAGE_SCN_LNK_NRELOC_OVFL}],
        [{"name": "_fn", "value": 0, "section": 1}],
    )
    with pytest.raises(ValueError, match="Extended COFF relocation"):
        Coff(ovfl_obj)


def test_format_instruction_diff() -> None:
    orig = b"\x55\x8b\xec\xb8\x01\x00\x00\x00\x5d\xc3"
    comp = b"\x55\x8b\xec\xb8\x02\x00\x00\x00\x5d\xc3"
    diff = format_instruction_diff(orig, comp, base_address=0x00401000)
    lines = diff.splitlines()
    assert "original" in lines[0] and "| yours" in lines[0]
    assert any(line.startswith("!") and "mov eax, 1" in line and "mov eax, 2" in line for line in lines)
    assert any(line.startswith(" ") and "push ebp" in line for line in lines)


def test_image_ok_states(tmp_path: Path) -> None:
    raw = b"\x55\x8b\xec\x90\x90\xc3"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": raw}],
    )
    pe = Pe(pe_path)

    pending = tmp_path / "pending.json"
    pending.write_text(json.dumps({"status": "pending_binary", "probes": []}), encoding="utf-8")
    assert image_ok(pe, pending) == (False, 0, 0)

    valid = tmp_path / "valid.json"
    valid.write_text(
        json.dumps(
            {
                "status": "verified",
                "probes": [
                    ["0x00401000", 3, hashlib.sha256(b"\x55\x8b\xec").hexdigest()],
                    ["0x00401003", 3, hashlib.sha256(b"\x90\x90\xc3").hexdigest()],
                ],
            }
        ),
        encoding="utf-8",
    )
    assert image_ok(pe, valid) == (True, 2, 2)

    valid_dict = tmp_path / "valid_dict.json"
    valid_dict.write_text(
        json.dumps(
            {
                "status": "verified",
                "probes": [
                    {
                        "address": "0x00401000",
                        "size": 3,
                        "sha256": hashlib.sha256(b"\x55\x8b\xec").hexdigest(),
                    },
                ],
            }
        ),
        encoding="utf-8",
    )
    assert image_ok(pe, valid_dict) == (True, 1, 1)

    mismatch = tmp_path / "mismatch.json"
    mismatch.write_text(
        json.dumps(
            {
                "status": "verified",
                "probes": [
                    ["0x00401000", 3, hashlib.sha256(b"\x55\x8b\xec").hexdigest()],
                    ["0x00401003", 3, hashlib.sha256(b"\xcc\xcc\xcc").hexdigest()],
                ],
            }
        ),
        encoding="utf-8",
    )
    assert image_ok(pe, mismatch) == (False, 1, 2)


def test_compiler_windows_path() -> None:
    assert compiler.windows_path("/home/dev/hexplore/src/a.c") == r"Z:\home\dev\hexplore\src\a.c"
    assert compiler.windows_path(Path("/a/b/c.obj")) == r"Z:\a\b\c.obj"
    assert compiler.windows_path(r"C:/MSVC/VC98/bin/cl.exe") == r"C:\MSVC\VC98\bin\cl.exe"


def test_recipe_names_uniqueness() -> None:
    units = [
        {
            "source": "src/a.c",
            "functions": [
                {"symbol": "_unique", "address": "0x00401000"},
                {"symbol": "_ambig", "address": "0x00401010"},
                {"symbol": "_same", "address": "0x00401020"},
            ],
        },
        {
            "source": "src/b.c",
            "functions": [
                {"symbol": "_ambig", "address": "0x00401030"},
                {"symbol": "_same", "address": 0x00401020},
                {"symbol": "_only_b", "address": "0x00401040"},
            ],
        },
    ]
    assert recipe_names(units) == {
        "_unique": 0x00401000,
        "_same": 0x00401020,
        "_only_b": 0x00401040,
    }


def test_compiler_msvc4_preset(tmp_path: Path, monkeypatch) -> None:
    assert "msvc4" in compiler.COMPILERS
    assert compiler.COMPILERS["msvc4"]["env"] == "HEXPLORE_MSVC4_ROOT"
    cl = tmp_path / "MSDEV" / "bin" / "cl.exe"
    cl.parent.mkdir(parents=True)
    cl.write_bytes(b"")
    monkeypatch.setenv("HEXPLORE_MSVC4_ROOT", str(tmp_path))
    assert compiler.compiler_root("msvc4") == tmp_path


def test_compiler_case_insensitive_and_env_dirs(tmp_path: Path, monkeypatch) -> None:
    bin_dir = tmp_path / "MSDEV" / "BIN"
    inc_dir = tmp_path / "MSDEV" / "INCLUDE"
    lib_dir = tmp_path / "MSDEV" / "LIB"
    mfc_inc = tmp_path / "MSDEV" / "MFC" / "INCLUDE"
    for d in (bin_dir, inc_dir, lib_dir, mfc_inc):
        d.mkdir(parents=True)
    cl = bin_dir / "CL.EXE"
    cl.write_bytes(b"")
    monkeypatch.setenv("HEXPLORE_MSVC4_ROOT", str(tmp_path))
    assert compiler.compiler_root("msvc4") == tmp_path
    found = compiler._find_tool_exe(tmp_path, "msvc4", "cl.exe")
    assert found == cl
    b_dirs, i_dirs, l_dirs = compiler._compiler_env_dirs(tmp_path, "msvc4", cl)
    assert bin_dir in b_dirs
    assert inc_dir in i_dirs
    assert mfc_inc in i_dirs
    assert lib_dir in l_dirs


def test_switch_label_extent_and_internal_dir32_relocs(tmp_path: Path) -> None:
    base = 0x00401000
    # Layout (16 bytes):
    #   +0x00: b8 <DIR32 $Ltable>  (5B)
    #   +0x05: c3                  (1B)   -- $L1 at +0x05
    #   +0x06: c3                  (1B)   -- $L2 at +0x06
    #   +0x07: 90                  (1B)
    #   +0x08: <DIR32 $L1>         (4B)   -- $Ltable at +0x08
    #   +0x0c: <DIR32 $L2>         (4B)
    pe_code = (
        b"\xb8"
        + struct.pack("<I", base + 0x08)
        + b"\xc3\xc3\x90"
        + struct.pack("<I", base + 0x05)
        + struct.pack("<I", base + 0x06)
    )
    obj_code = b"\xb8\x00\x00\x00\x00\xc3\xc3\x90\x00\x00\x00\x00\x00\x00\x00\x00"
    pe_path = build_pe(
        tmp_path / "switch.exe",
        [{"name": ".text", "rva": 0x1000, "raw": pe_code}],
    )
    obj_path = build_coff(
        tmp_path / "switch.obj",
        [
            {
                "name": ".text",
                "data": obj_code,
                "relocs": [
                    (0x01, 3, IMAGE_REL_I386_DIR32),
                    (0x08, 1, IMAGE_REL_I386_DIR32),
                    (0x0C, 2, IMAGE_REL_I386_DIR32),
                ],
            }
        ],
        [
            {"name": "_switch_fn", "value": 0x00, "section": 1, "storage": IMAGE_SYM_CLASS_EXTERNAL},
            {"name": "$L1", "value": 0x05, "section": 1, "storage": IMAGE_SYM_CLASS_LABEL},
            {"name": "$L2", "value": 0x06, "section": 1, "storage": IMAGE_SYM_CLASS_LABEL},
            {"name": "$Ltable", "value": 0x08, "section": 1, "storage": IMAGE_SYM_CLASS_STATIC},
        ],
    )
    res = compare(
        Coff(obj_path),
        Pe(pe_path),
        [{"address": base, "symbol": "_switch_fn", "size": len(pe_code)}],
    )
    assert res[0]["verdict"] == "match"
    assert res[0]["compiled_extent"] == len(pe_code)

    bad_pe_code = (
        b"\xb8"
        + struct.pack("<I", base + 0x08)
        + b"\xc3\xc3\x90"
        + struct.pack("<I", base + 0x05)
        + struct.pack("<I", base + 0x05)  # wrong target VA for $L2
    )
    bad_pe_path = build_pe(
        tmp_path / "switch_bad.exe",
        [{"name": ".text", "rva": 0x1000, "raw": bad_pe_code}],
    )
    bad_res = compare(
        Coff(obj_path),
        Pe(bad_pe_path),
        [{"address": base, "symbol": "_switch_fn", "size": len(bad_pe_code)}],
    )
    assert bad_res[0]["verdict"] != "match"
    assert any("DIR32 mismatch" in err and "$L2" in err for err in bad_res[0]["errors"])


def test_msvc4_t_float_literal_match(tmp_path: Path) -> None:
    good_val = struct.pack("<d", 1.5)
    bad_val = struct.pack("<d", 2.5)
    pe_code = b"\xdd\x05" + struct.pack("<I", 0x00402000) + b"\xc3"
    obj_code = b"\xdd\x05\x00\x00\x00\x00\xc3"
    obj_path = build_coff(
        tmp_path / "tfloat.obj",
        [
            {
                "name": ".text",
                "data": obj_code,
                "relocs": [(2, 1, IMAGE_REL_I386_DIR32)],
            },
            {"name": ".rdata", "data": good_val},
        ],
        [
            {"name": "_fn", "value": 0, "section": 1},
            {"name": "$T117", "value": 0, "section": 2},
        ],
    )
    pe_ok = build_pe(
        tmp_path / "tfloat_ok.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": pe_code},
            {"name": ".rdata", "rva": 0x2000, "raw": good_val},
        ],
    )
    res_ok = compare(
        Coff(obj_path),
        Pe(pe_ok),
        [{"address": 0x00401000, "symbol": "_fn", "size": len(pe_code)}],
    )
    assert res_ok[0]["verdict"] == "match"

    pe_bad = build_pe(
        tmp_path / "tfloat_bad.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": pe_code},
            {"name": ".rdata", "rva": 0x2000, "raw": bad_val},
        ],
    )
    res_bad = compare(
        Coff(obj_path),
        Pe(pe_bad),
        [{"address": 0x00401000, "symbol": "_fn", "size": len(pe_code)}],
    )
    assert res_bad[0]["verdict"] != "match"
    assert any("Literal content mismatch" in err and "$T117" in err for err in res_bad[0]["errors"])
