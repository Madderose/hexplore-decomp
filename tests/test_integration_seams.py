"""Cross-module integration seam tests across analyzer, matcher, hexcheck, queue, and compare_builds."""

from __future__ import annotations

import json
import struct
from pathlib import Path
from typing import Any

import pytest

import analyze_exe
import build_and_match
import compare
import compare_builds
import compiler
import hexcheck
import swarm_queue
from test_analyze_exe import _build_synthetic_pe32
from test_compare import build_coff, build_pe


def test_analyze_exe_image_check_accepted_by_build_and_match(tmp_path: Path) -> None:
    exe_path = tmp_path / "hexplore_synth.exe"
    _build_synthetic_pe32(exe_path)
    build_dir = tmp_path / "build"
    report_path = tmp_path / "report.md"

    analyze_exe.analyze_exe(
        exe_path=exe_path,
        write_build=True,
        build_dir=build_dir,
        report_path=report_path,
    )

    pe = compare.Pe(exe_path)
    ok, matched, total = build_and_match.image_ok(pe, build_dir / "image_check.json")
    assert ok is True
    assert total > 0
    assert matched == total


def test_compare_builds_extract_coff_function_normalizes_renamed_reloc(tmp_path: Path) -> None:
    # push ebp; mov ebp, esp; call rel32(0); pop ebp; ret
    code = b"\x55\x8b\xec\xe8\x00\x00\x00\x00\x5d\xc3"
    obj_a = build_coff(
        tmp_path / "a.obj",
        [{"name": ".text", "data": code, "flags": 0x60000020, "relocs": [(4, 1, compare.IMAGE_REL_I386_REL32)]}],
        [
            {"name": "_FUN_00401000", "value": 0, "section": 1},
            {"name": "_helper_old", "value": 0, "section": 0},
        ],
    )
    obj_b = build_coff(
        tmp_path / "b.obj",
        [{"name": ".text", "data": code, "flags": 0x60000020, "relocs": [(4, 1, compare.IMAGE_REL_I386_REL32)]}],
        [
            {"name": "_FUN_00401000", "value": 0, "section": 1},
            {"name": "_helper_renamed", "value": 0, "section": 0},
        ],
    )

    fn_a = compare_builds._extract_coff_function(
        compare.Coff(obj_a),
        "FUN_00401000",
        size=len(code),
        symbols_map={"_helper_old": "0x00401020"},
    )
    fn_b = compare_builds._extract_coff_function(
        compare.Coff(obj_b),
        "FUN_00401000",
        size=len(code),
        symbols_map={"_helper_renamed": "0x00401020"},
    )
    assert fn_a is not None
    assert fn_a == fn_b


def test_hexcheck_check_candidate_match_and_mismatch(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    orig_code = b"\x55\x8b\xec\xb8\x01\x00\x00\x00\x5d\xc3"
    bad_code = b"\x55\x8b\xec\xb8\x02\x00\x00\x00\x5d\xc3"

    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": orig_code}],
    )
    pack_dir = tmp_path / "pack"
    pack_dir.mkdir()
    (pack_dir / "pack.json").write_text(
        json.dumps(
            {
                "address": "0x00401000",
                "size": len(orig_code),
                "symbol": "FUN_00401000",
                "compiler": "msvc6",
                "flags": ["/O2"],
                "accept_also": [],
            }
        ),
        encoding="utf-8",
    )
    src_path = tmp_path / "fun_00401000.c"
    src_path.write_text(
        "// @hexplore 0x00401000\n// src: GUESS 0x00401000\nint FUN_00401000(void) { return 1; }\n",
        encoding="utf-8",
    )

    def _make_fake_run(payload: bytes):
        def _fake_run(tool: str, comp: str, args: list[str]) -> int:
            fo_arg = next(a for a in args if a.startswith("/Fo"))
            obj_out = Path(fo_arg[3:])
            build_coff(
                obj_out,
                [{"name": ".text", "data": payload, "flags": 0x60000020}],
                [{"name": "_FUN_00401000", "value": 0, "section": 1}],
            )
            return 0

        return _fake_run

    monkeypatch.setattr(compiler, "run", _make_fake_run(orig_code))
    match_res = hexcheck.check_candidate(src_path, pack_dir, pe_path)
    assert match_res["verdict"] == "MATCH"

    verdict_info = swarm_queue._read_verdict(match_res)
    assert verdict_info["verdict"] == "MATCH"
    assert "Q9" in verdict_info["rule_flags"]

    monkeypatch.setattr(compiler, "run", _make_fake_run(bad_code))
    mismatch_res = hexcheck.check_candidate(src_path, pack_dir, pe_path)
    assert mismatch_res["verdict"] == "MISMATCH"
    assert "original" in mismatch_res["diff"]
    assert "| yours" in mismatch_res["diff"]
    assert "!" in mismatch_res["diff"]


def test_sym_directive_and_units_json_persistence(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    # mov eax, dword ptr [0x00440140]; ret
    orig_code = b"\xa1\x40\x01\x44\x00\xc3"
    pe_path = build_pe(
        tmp_path / "game.exe",
        [
            {"name": ".text", "rva": 0x1000, "raw": orig_code},
            {"name": ".data", "rva": 0x40000, "raw": b"\x00" * 0x200, "flags": 0xC0000040},
        ],
    )
    pack_dir = tmp_path / "pack"
    pack_dir.mkdir()
    (pack_dir / "pack.json").write_text(
        json.dumps(
            {
                "address": "0x00401000",
                "size": len(orig_code),
                "symbol": "FUN_00401000",
                "compiler": "msvc4",
                "flags": ["/O2"],
                "accept_also": [],
                "symbols": {},
            }
        ),
        encoding="utf-8",
    )
    src_path = tmp_path / "fun_00401000.c"
    src_path.write_text(
        "// @hexplore 0x00401000\n"
        "// src: EXE 0x00401000\n"
        "// @sym g_counter 0x00440140\n"
        "extern int g_counter;\n"
        "int FUN_00401000(void) { return g_counter; }\n",
        encoding="utf-8",
    )

    def _fake_run(tool: str, comp: str, args: list[str]) -> int:
        fo_arg = next(a for a in args if a.startswith("/Fo"))
        obj_out = Path(fo_arg[3:])
        build_coff(
            obj_out,
            [
                {
                    "name": ".text",
                    "data": b"\xa1\x00\x00\x00\x00\xc3",
                    "flags": 0x60000020,
                    "relocs": [(1, 1, compare.IMAGE_REL_I386_DIR32)],
                }
            ],
            [
                {"name": "_FUN_00401000", "value": 0, "section": 1},
                {"name": "_g_counter", "value": 0, "section": 0},
            ],
        )
        return 0

    monkeypatch.setattr(compiler, "run", _fake_run)
    res = hexcheck.check_candidate(src_path, pack_dir, pe_path)
    assert res["verdict"] == "MATCH"
    assert res["symbols_used"] == {"_g_counter": "0x00440140"}

    totals = swarm_queue.update_units_json_atomic(
        root=tmp_path,
        unit_rel="src/staging/fun_00401000.c",
        compiler="msvc4",
        flags="/O2",
        fn_address="0x00401000",
        fn_name="FUN_00401000",
        fn_size=len(orig_code),
        fn_symbol="_FUN_00401000",
        symbols=res["symbols_used"],
    )
    assert totals == {"units": 1, "functions": 1, "bytes": len(orig_code)}

    doc = json.loads((tmp_path / "build" / "units.json").read_text(encoding="utf-8"))
    unit = doc["units"][0]
    assert unit["flags"] == ["/O2"]
    assert unit["symbols"] == {"_g_counter": "0x00440140"}
    assert unit["functions"][0]["symbol"] == "_FUN_00401000"
    assert unit["functions"][0]["name"] == "FUN_00401000"


def test_hexcheck_mismatch_keeps_best_flag_set_not_last(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    orig_code = b"\x55\x8b\xec\xb8\x01\x00\x00\x00\x5d\xc3"
    one_byte_diff = b"\x55\x8b\xec\xb8\x02\x00\x00\x00\x5d\xc3"
    five_byte_diff = b"\x55\x8b\xec\x90\x90\x90\x90\x90\x5d\xc3"

    pe_path = build_pe(
        tmp_path / "game.exe",
        [{"name": ".text", "rva": 0x1000, "raw": orig_code}],
    )
    pack_dir = tmp_path / "pack"
    pack_dir.mkdir()
    (pack_dir / "pack.json").write_text(
        json.dumps(
            {
                "address": "0x00401000",
                "size": len(orig_code),
                "symbol": "FUN_00401000",
                "compiler": "msvc4",
                "flags": ["/O2", "/G5"],
                "accept_also": [["/Od"]],
            }
        ),
        encoding="utf-8",
    )
    src_path = tmp_path / "fun_00401000.c"
    src_path.write_text(
        "// @hexplore 0x00401000\n// src: EXE 0x00401000\nint FUN_00401000(void) { return 2; }\n",
        encoding="utf-8",
    )

    def _fake_run(tool: str, comp: str, args: list[str]) -> int:
        fo_arg = next(a for a in args if a.startswith("/Fo"))
        obj_out = Path(fo_arg[3:])
        payload = five_byte_diff if "/Od" in args else one_byte_diff
        build_coff(
            obj_out,
            [{"name": ".text", "data": payload, "flags": 0x60000020}],
            [{"name": "_FUN_00401000", "value": 0, "section": 1}],
        )
        return 0

    monkeypatch.setattr(compiler, "run", _fake_run)
    res = hexcheck.check_candidate(src_path, pack_dir, pe_path)
    assert res["verdict"] == "MISMATCH"
    assert res["flags"] == ["/O2", "/G5"]
    assert res["compare"]
    assert len(res["compare"]["byte_differences"]) == 1

    report = hexcheck._format_lint_report(res)
    assert "flags: /O2 /G5" in report
