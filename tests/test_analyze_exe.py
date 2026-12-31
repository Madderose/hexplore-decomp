"""Unit tests for tools/analyze_exe.py using a synthetic PE32 executable."""

from __future__ import annotations

import hashlib
import json
import struct
from pathlib import Path

from analyze_exe import analyze_exe, main


def _build_synthetic_pe32(path: Path) -> dict[str, bytes]:
    """Create a tiny valid PE32 executable with:
    - Linker version 6.0 (MSVC 6.0)
    - .text at VA 0x00401000:
        0x00401000: func1 (entry) -> pushes string VA 0x00402000, calls func2, returns
        0x00401020: func2 (game)  -> simple arithmetic, returns
        0x00401040: thunk         -> jmp dword ptr [0x00402020] (FF 25)
    - .rdata at VA 0x00402000:
        0x00402000: "Hello Hexplore\\0"
    """
    image_base = 0x00400000
    text_rva = 0x1000
    rdata_rva = 0x2000
    file_align = 0x200
    sec_align = 0x1000

    func1_va = image_base + text_rva + 0x00  # 0x00401000
    func2_va = image_base + text_rva + 0x20  # 0x00401020
    thunk_va = image_base + text_rva + 0x40  # 0x00401040
    str_va = image_base + rdata_rva + 0x00   # 0x00402000
    iat_va = image_base + rdata_rva + 0x20   # 0x00402020

    # func1: push ebp; mov ebp, esp; push str_va; call func2; add esp, 4; pop ebp; ret
    call_src_next = func1_va + 3 + 5 + 5
    rel_to_func2 = func2_va - call_src_next
    func1 = (
        b"\x55\x8b\xec"
        + b"\x68" + struct.pack("<I", str_va)
        + b"\xe8" + struct.pack("<i", rel_to_func2)
        + b"\x83\xc4\x04"
        + b"\x5d\xc3"
    )
    assert len(func1) == 18

    # func2: push ebp; mov ebp, esp; mov eax, [ebp+8]; add eax, 1; mov edx, eax; xor eax, eax; mov eax, edx; pop ebp; ret
    func2 = (
        b"\x55\x8b\xec"
        b"\x8b\x45\x08"
        b"\x83\xc0\x01"
        b"\x89\xc2"
        b"\x31\xc0"
        b"\x89\xd0"
        b"\x5d\xc3"
    )
    assert len(func2) == 17

    # thunk: jmp dword ptr [iat_va]
    thunk = b"\xff\x25" + struct.pack("<I", iat_va)
    assert len(thunk) == 6

    text_content = bytearray()
    text_content.extend(func1)
    text_content.extend(b"\xcc" * (0x20 - len(text_content)))
    text_content.extend(func2)
    text_content.extend(b"\xcc" * (0x40 - len(text_content)))
    text_content.extend(thunk)
    text_vsize = len(text_content)
    text_raw = bytes(text_content).ljust(file_align, b"\x00")

    rdata_content = bytearray()
    rdata_content.extend(b"Hello Hexplore\x00")
    rdata_content.extend(b"\x00" * (0x20 - len(rdata_content)))
    rdata_content.extend(b"\x00\x00\x00\x00")
    rdata_vsize = len(rdata_content)
    rdata_raw = bytes(rdata_content).ljust(file_align, b"\x00")

    # DOS header (128 bytes)
    dos = bytearray(0x80)
    dos[0:2] = b"MZ"
    struct.pack_into("<I", dos, 0x3C, 0x80)

    # PE signature + COFF header
    pe_sig = b"PE\x00\x00"
    coff = struct.pack(
        "<HHIIIHH",
        0x014C,      # Machine: I386
        2,           # NumberOfSections
        0x35B00000,  # TimeDateStamp (1998-07-17 UTC)
        0,           # PointerToSymbolTable
        0,           # NumberOfSymbols
        0xE0,        # SizeOfOptionalHeader (PE32)
        0x0102,      # Characteristics: EXECUTABLE_IMAGE | 32BIT_MACHINE
    )

    # PE32 Optional header (224 bytes)
    opt = bytearray(0xE0)
    struct.pack_into("<H", opt, 0, 0x010B)       # Magic: PE32
    opt[2] = 6                                   # MajorLinkerVersion
    opt[3] = 0                                   # MinorLinkerVersion
    struct.pack_into("<I", opt, 4, file_align)   # SizeOfCode
    struct.pack_into("<I", opt, 8, file_align)   # SizeOfInitializedData
    struct.pack_into("<I", opt, 16, text_rva)    # AddressOfEntryPoint
    struct.pack_into("<I", opt, 20, text_rva)    # BaseOfCode
    struct.pack_into("<I", opt, 24, rdata_rva)   # BaseOfData
    struct.pack_into("<I", opt, 28, image_base)  # ImageBase
    struct.pack_into("<I", opt, 32, sec_align)   # SectionAlignment
    struct.pack_into("<I", opt, 36, file_align)  # FileAlignment
    struct.pack_into("<H", opt, 40, 4)           # MajorOSVersion
    struct.pack_into("<H", opt, 48, 4)           # MajorSubsystemVersion
    struct.pack_into("<I", opt, 56, 0x3000)      # SizeOfImage
    struct.pack_into("<I", opt, 60, file_align)  # SizeOfHeaders
    struct.pack_into("<H", opt, 68, 2)           # Subsystem: WINDOWS_GUI
    struct.pack_into("<I", opt, 92, 16)          # NumberOfRvaAndSizes

    def make_sec_hdr(name: bytes, vsize: int, rva: int, rsize: int, rptr: int, chars: int) -> bytes:
        return struct.pack(
            "<8sIIIIIIHHI",
            name.ljust(8, b"\x00"),
            vsize,
            rva,
            rsize,
            rptr,
            0,
            0,
            0,
            0,
            chars,
        )

    sec_text = make_sec_hdr(b".text", text_vsize, text_rva, file_align, 0x200, 0x60000020)
    sec_rdata = make_sec_hdr(b".rdata", rdata_vsize, rdata_rva, file_align, 0x400, 0x40000040)

    headers = bytes(dos) + pe_sig + coff + bytes(opt) + sec_text + sec_rdata
    assert len(headers) <= file_align
    headers = headers.ljust(file_align, b"\x00")

    path.write_bytes(headers + text_raw + rdata_raw)
    return {
        "func1": func1,
        "func2": func2,
        "thunk": thunk,
        "func1_va": f"0x{func1_va:08x}",
        "func2_va": f"0x{func2_va:08x}",
        "thunk_va": f"0x{thunk_va:08x}",
    }


def test_analyze_synthetic_pe32_writes_valid_build_and_report(tmp_path: Path) -> None:
    exe_path = tmp_path / "synthetic_hexplore.exe"
    build_dir = tmp_path / "build"
    report_path = tmp_path / "local" / "analysis_report.md"
    info = _build_synthetic_pe32(exe_path)

    result = analyze_exe(
        exe_path=exe_path,
        write_build=True,
        build_dir=build_dir,
        report_path=report_path,
        max_probes=16,
    )

    assert result["fingerprint"]["compiler"] == "MSVC 6.0"
    assert result["pe"]["linker_version"] == "6.0"
    assert result["pe"]["image_base"] == "0x00400000"
    assert result["pe"]["entry_point"] == info["func1_va"]

    # Check function discovery & classification
    fn_map = {f["address"]: f for f in result["function_index"]}
    assert set(fn_map.keys()) == {info["func1_va"], info["func2_va"], info["thunk_va"]}

    f1 = fn_map[info["func1_va"]]
    assert f1["kind"] == "entry"
    assert f1["size"] == len(info["func1"])
    assert f1["callees_count"] == 1
    assert f1["callers_count"] == 0
    assert "Hello Hexplore" in f1["strings"]
    assert f1["section"] == ".text"
    assert f1["name"] == f"FUN_{info['func1_va'][2:]}"

    f2 = fn_map[info["func2_va"]]
    assert f2["kind"] == "game"
    assert f2["size"] == len(info["func2"])
    assert f2["callers_count"] == 1
    assert f2["callees_count"] == 0

    th = fn_map[info["thunk_va"]]
    assert th["kind"] == "thunk"
    assert th["size"] == len(info["thunk"])

    # Verify image_check.json schema & SHA-256 probes (no raw bytes)
    image_check = json.loads((build_dir / "image_check.json").read_text(encoding="utf-8"))
    assert image_check["status"] == "verified"
    assert image_check["release"] == "synthetic_hexplore.exe (analyzed)"
    assert image_check["image_base"] == "0x00400000"
    assert image_check["linker_version"] == "6.0"
    assert image_check["detected_compiler"] == "MSVC 6.0"
    assert len(image_check["probes"]) == 2  # func1 and func2 (thunk excluded)
    assert image_check["probes"][0] == [
        info["func1_va"],
        len(info["func1"]),
        hashlib.sha256(info["func1"]).hexdigest(),
    ]
    assert image_check["probes"][1] == [
        info["func2_va"],
        len(info["func2"]),
        hashlib.sha256(info["func2"]).hexdigest(),
    ]

    # Verify function_index.json schema
    func_index = json.loads((build_dir / "function_index.json").read_text(encoding="utf-8"))
    assert len(func_index) == 3
    for entry in func_index:
        assert set(entry.keys()) == {
            "address",
            "size",
            "section",
            "kind",
            "name",
            "callers_count",
            "callees_count",
            "strings",
        }

    # Verify symbols.json schema
    symbols = json.loads((build_dir / "symbols.json").read_text(encoding="utf-8"))
    assert set(symbols.keys()) == {"functions", "data", "imports"}
    assert symbols["functions"][info["func1_va"]] == f1["name"]
    assert symbols["functions"][info["func2_va"]] == f2["name"]
    assert symbols["functions"][info["thunk_va"]] == th["name"]

    # Verify Markdown report created and contains no raw byte dump
    assert report_path.is_file()
    report = report_path.read_text(encoding="utf-8")
    assert "MSVC 6.0" in report
    assert ".text" in report
    assert ".rdata" in report
    assert "Hello Hexplore" in report
    assert "Identity Probes" in report


def test_analyze_exe_cli(tmp_path: Path) -> None:
    exe_path = tmp_path / "cli_test.exe"
    build_dir = tmp_path / "cli_build"
    report_path = tmp_path / "reports" / "out.md"
    _build_synthetic_pe32(exe_path)

    rc = main(
        [
            "--exe",
            str(exe_path),
            "--write-build",
            "--build-dir",
            str(build_dir),
            "--report",
            str(report_path),
            "--max-probes",
            "4",
        ]
    )
    assert rc == 0
    assert (build_dir / "image_check.json").is_file()
    assert (build_dir / "function_index.json").is_file()
    assert (build_dir / "symbols.json").is_file()
    assert report_path.is_file()


def test_fingerprint_msvc4_variants() -> None:
    from analyze_exe import _fingerprint_compiler

    assert _fingerprint_compiler(3, 0, b"")["compiler"] == "MSVC 4.0"
    assert _fingerprint_compiler(3, 10, b"")["compiler"] == "MSVC 4.1"
    assert _fingerprint_compiler(3, 5, b"")["compiler"] == "MSVC 4.x"
    assert _fingerprint_compiler(4, 20, b"")["compiler"] == "MSVC 4.2"
    assert _fingerprint_compiler(4, 0, b"")["compiler"] == "MSVC 4.x"


def test_exclude_sections_skips_dead_exec_section(tmp_path: Path) -> None:
    exe_path = tmp_path / "with_cms.exe"
    _build_synthetic_pe32(exe_path)
    raw = bytearray(exe_path.read_bytes())

    # Patch linker version to 3.10 (MSVC 4.1) and add a 3rd executable section .cms_t
    e_lfanew = struct.unpack_from("<I", raw, 0x3C)[0]
    struct.pack_into("<H", raw, e_lfanew + 6, 3)       # NumberOfSections = 3
    raw[e_lfanew + 24 + 2] = 3                         # MajorLinkerVersion
    raw[e_lfanew + 24 + 3] = 10                        # MinorLinkerVersion
    struct.pack_into("<I", raw, e_lfanew + 24 + 56, 0x4000)  # SizeOfImage

    sec_off = e_lfanew + 24 + 0xE0 + 2 * 40
    cms_stub = b"\x55\x8b\xec\x33\xc0\x5d\xc3"
    cms_raw_off = len(raw)
    cms_sec = struct.pack(
        "<8sIIIIIIHHI",
        b".cms_t".ljust(8, b"\x00"),
        len(cms_stub),
        0x3000,
        0x200,
        cms_raw_off,
        0,
        0,
        0,
        0,
        0x60000020,
    )
    raw[sec_off : sec_off + 40] = cms_sec
    raw.extend(cms_stub.ljust(0x200, b"\x00"))
    exe_path.write_bytes(bytes(raw))

    res_all = analyze_exe(exe_path)
    assert res_all["fingerprint"]["compiler"] == "MSVC 4.1"
    assert any(f["section"] == ".cms_t" for f in res_all["function_index"])

    res_excl = analyze_exe(exe_path, exclude_sections=[".cms_t"])
    assert res_excl["fingerprint"]["compiler"] == "MSVC 4.1"
    assert all(f["section"] != ".cms_t" for f in res_excl["function_index"])
    assert any(f["section"] == ".text" for f in res_excl["function_index"])
    assert res_excl["image_check"]["excluded_sections"] == [".cms_t"]
    assert all(p[0] != "0x00403000" for p in res_excl["image_check"]["probes"])


def test_pairing_nop_inside_function_does_not_split(tmp_path: Path) -> None:
    exe_path = tmp_path / "pairing_nop.exe"
    _build_synthetic_pe32(exe_path)
    raw = bytearray(exe_path.read_bytes())

    e_lfanew = struct.unpack_from("<I", raw, 0x3C)[0]
    sec_off = e_lfanew + 24 + 0xE0
    _name, _vsize, _rva, _raw_size, raw_ptr = struct.unpack_from("<8sIIII", raw, sec_off)

    # Function at 0x00401000 (16B-aligned) with an unaligned 0x90 + push ebx; push esi inside.
    # It must NOT be split at the unaligned offset 0x00401009.
    func_with_nop = b"\x55\x8b\xec\x85\xc0\x74\x02\x90\x53\x56\x5e\x5b\x5d\xc3"
    assert len(func_with_nop) == 14
    raw[raw_ptr : raw_ptr + 64] = func_with_nop.ljust(64, b"\xcc")
    exe_path.write_bytes(bytes(raw))

    res = analyze_exe(exe_path)
    fn_addrs = {f["address"] for f in res["function_index"]}
    assert "0x00401000" in fn_addrs
    assert "0x00401008" not in fn_addrs
    f0 = next(f for f in res["function_index"] if f["address"] == "0x00401000")
    assert f0["size"] == len(func_with_nop)


def test_conditional_branch_into_aligned_tail_does_not_split(tmp_path: Path) -> None:
    exe_path = tmp_path / "branch_tail.exe"
    _build_synthetic_pe32(exe_path)
    raw = bytearray(exe_path.read_bytes())

    e_lfanew = struct.unpack_from("<I", raw, 0x3C)[0]
    sec_off = e_lfanew + 24 + 0xE0
    _name, _vsize, _rva, _raw_size, raw_ptr = struct.unpack_from("<8sIIII", raw, sec_off)

    # 16B head at 0x00401000 ending with ret at 0x0040100f; jne jumps to aligned tail at 0x00401010.
    # Total size is 22 bytes; 0x00401010 has zero callers and must stay part of 0x00401000.
    head = (
        b"\xa1\x88\xe1\x44\x00"  # mov eax, [0x0044e188] (5)
        b"\x83\xf8\x01"          # cmp eax, 1 (3)
        b"\x75\x06"              # jne +6 -> 0x00401010 (2)
        b"\xa1\x8c\xe1\x44\x00"  # mov eax, [0x0044e18c] (5)
        b"\xc3"                  # ret (1)
    )
    tail = b"\xa1\x74\xe1\x44\x00\xc3"  # mov eax, [0x0044e174]; ret (6)
    combined = head + tail
    assert len(head) == 16 and len(combined) == 22

    raw[raw_ptr : raw_ptr + 64] = combined.ljust(64, b"\xcc")
    exe_path.write_bytes(bytes(raw))

    res = analyze_exe(exe_path)
    fn_addrs = {f["address"] for f in res["function_index"]}
    assert "0x00401000" in fn_addrs
    assert "0x00401010" not in fn_addrs
    f0 = next(f for f in res["function_index"] if f["address"] == "0x00401000")
    assert f0["size"] == 22
