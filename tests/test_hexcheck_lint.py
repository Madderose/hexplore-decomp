"""Unit tests for hexcheck.py standards linter."""

from __future__ import annotations

import json
from pathlib import Path

from hexcheck import _strip_comments_and_strings, lint_source


def _rules(res: dict, bucket: str = "refused") -> list[str]:
    return [item["rule"] for item in res[bucket]]


def test_strip_comments_and_strings_preserves_line_numbers() -> None:
    src = (
        "int a = 1; // undefined4 param_1\n"
        "/* multi\n"
        "   local_10 uVar1\n"
        "*/\n"
        'const char *s = "in_EAX CONCAT44";\n'
        "char c = 'x';\n"
        "int b = 2;\n"
    )
    stripped = _strip_comments_and_strings(src)
    assert stripped.count("\n") == src.count("\n")
    assert "undefined4" not in stripped
    assert "local_10" not in stripped
    assert "in_EAX" not in stripped
    assert '""' in stripped
    assert "''" in stripped
    assert "int b = 2;" in stripped.splitlines()[-1]


def test_q3_catches_all_decompiler_leftovers() -> None:
    src = "\n".join(
        [
            "// src: EXE",
            "void example(int param_1) {",
            "    undefined1 a;",
            "    undefined2 b;",
            "    undefined4 c;",
            "    undefined8 d;",
            "    int x = CONCAT44(a, b);",
            "    int y = SUB41(c, 0);",
            "    int z = ZEXT14(a);",
            "    int w = SEXT14(a);",
            "    int uVar1 = 0;",
            "    int iVar2 = 0;",
            "    float fVar3 = 0.0f;",
            "    void *pVar4 = 0;",
            "    int local_10 = 1;",
            "    int local_1c = 2;",
            "    int local_4 = 3;",
            "    int r1 = in_EAX;",
            "    int r2 = in_STACK_00000004;",
            "    int r3 = in_XMM0;",
            "}",
        ]
    )
    res = lint_source(src)
    assert not res["ok"]
    q3_lines = {item["line"] for item in res["refused"] if item["rule"] == "Q3"}
    for line in range(2, 21):
        assert line in q3_lines, f"Expected Q3 refusal on line {line}"


def test_q3_no_false_positives_on_normal_names_comments_or_strings() -> None:
    src = "\n".join(
        [
            "// src: EXE",
            "// Old Ghidra note: undefined4 local_10 param_1 in_EAX uVar1 CONCAT44",
            "/* block comment: local_1c fVar2 pVar3 */",
            "int handle_items(int local_count, int local_face, int in_out_count) {",
            '    const char *msg = "undefined4 local_10 param_1 in_EAX";',
            "    int total = local_count + local_face + in_out_count;",
            "    return msg ? total : 0;",
            "}",
        ]
    )
    res = lint_source(src)
    assert res["ok"]
    assert res["refused"] == []
    assert res["flags"] == []


def test_q4_refuses_raw_byte_offset_and_allows_exception() -> None:
    bad = (
        "// src: EXE\n"
        "int read_hp(void *entity) {\n"
        "    return *(int*)((char*)entity + 0x1c);\n"
        "}\n"
    )
    res_bad = lint_source(bad)
    assert not res_bad["ok"]
    assert "Q4" in _rules(res_bad)
    assert res_bad["refused"][0]["line"] == 3

    bad_u8 = (
        "// src: EXE\n"
        "int read_flag(void *entity) {\n"
        "    return *((uint8_t*)entity + 0x04);\n"
        "}\n"
    )
    res_u8 = lint_source(bad_u8)
    assert not res_u8["ok"]
    assert "Q4" in _rules(res_u8)

    ok_prev = (
        "// src: EXE\n"
        "int read_hp(void *entity) {\n"
        "    // RULE-EXCEPTION: Q4 verified union padding\n"
        "    return *(int*)((unsigned char*)entity + 0x1c);\n"
        "}\n"
    )
    assert lint_source(ok_prev)["ok"]

    ok_same = (
        "// src: EXE\n"
        "int read_hp(void *entity) {\n"
        "    return *(int*)((BYTE*)entity + 0x1c); // RULE-EXCEPTION: Q4\n"
        "}\n"
    )
    assert lint_source(ok_same)["ok"]


def test_q5_refuses_shared_type_redef_and_allows_forward_decl(tmp_path: Path) -> None:
    inc = tmp_path / "include"
    sub = inc / "game"
    sub.mkdir(parents=True)
    (sub / "types.h").write_text(
        "struct Player {\n    int hp;\n    int mp;\n};\n"
        "typedef struct {\n    float x;\n    float y;\n} Vec2;\n"
        "enum State { STATE_IDLE = 0 };\n",
        encoding="utf-8",
    )

    redef = (
        "// src: EXE\n"
        "struct Player {\n"
        "    int hp;\n"
        "};\n"
        "typedef struct {\n"
        "    float x;\n"
        "} Vec2;\n"
        "enum State { STATE_RUN = 1 };\n"
    )
    res = lint_source(redef, include_dir=inc)
    assert not res["ok"]
    msgs = [item["message"] for item in res["refused"] if item["rule"] == "Q5"]
    assert len(msgs) == 3
    assert any("Player" in m for m in msgs)
    assert any("Vec2" in m for m in msgs)
    assert any("State" in m for m in msgs)

    fwd = (
        "// src: EXE\n"
        "struct Player;\n"
        "typedef struct Player Player;\n"
        "int get_hp(struct Player *p) { return p ? 1 : 0; }\n"
    )
    assert lint_source(fwd, include_dir=inc)["ok"]


def test_q6_refuses_conflicting_symbol_and_allows_matching_target() -> None:
    symbols = {
        "functions": {
            "0x00401000": "player_tick",
            "0x00402000": "enemy_tick",
        },
        "data": {
            "0x00405000": "g_world",
        },
    }

    conflict = (
        "// src: EXE\n"
        "void player_tick(void) {\n"
        "}\n"
    )
    res_conflict = lint_source(conflict, symbols=symbols, target_address="0x00402000")
    assert not res_conflict["ok"]
    assert "Q6" in _rules(res_conflict)

    matching = (
        "// src: EXE\n"
        "void player_tick(void) {\n"
        "}\n"
    )
    assert lint_source(matching, symbols=symbols, target_address="0x00401000")["ok"]

    # Flat {name: addr} form should also work.
    flat = {"player_tick": "0x00401000"}
    assert not lint_source(conflict, symbols=flat, target_address=0x00403000)["ok"]
    assert lint_source(matching, symbols=flat, target_address=0x00401000)["ok"]

    # Global variable conflict check.
    g_conflict = (
        "// src: EXE\n"
        "int g_world = 0;\n"
    )
    assert not lint_source(g_conflict, symbols=symbols, target_address="0x00406000")["ok"]


def test_q7_refuses_asm_and_volatile_unless_annotated() -> None:
    bad_asm = (
        "// src: EXE\n"
        "void f(void) {\n"
        "    __asm {\n"
        "        nop\n"
        "    }\n"
        "}\n"
    )
    res = lint_source(bad_asm)
    assert not res["ok"]
    assert "Q7" in _rules(res)

    bad_asm_paren = (
        "// src: EXE\n"
        "void f(void) {\n"
        '    asm("nop");\n'
        "}\n"
    )
    assert not lint_source(bad_asm_paren)["ok"]

    ok_orig_asm = (
        "// src: EXE\n"
        "void f(void) {\n"
        "    // ORIGINAL-ASM: cpuid helper\n"
        "    __asm {\n"
        "        nop\n"
        "    }\n"
        "}\n"
    )
    assert lint_source(ok_orig_asm)["ok"]

    bad_vol = (
        "// src: EXE\n"
        "void f(void) {\n"
        "    volatile int dummy = 0;\n"
        "    (void)dummy;\n"
        "}\n"
    )
    res_vol = lint_source(bad_vol)
    assert not res_vol["ok"]
    assert "Q7" in _rules(res_vol)

    ok_vol = (
        "// src: EXE\n"
        "void f(void) {\n"
        "    // RULE-EXCEPTION: Q7 MMIO register access\n"
        "    volatile int reg = 0;\n"
        "    (void)reg;\n"
        "}\n"
    )
    assert lint_source(ok_vol)["ok"]


def test_q9_flags_missing_src_and_fun_placeholder() -> None:
    missing_src = "void FUN_00401000(void) {}\n"
    res = lint_source(missing_src)
    assert res["ok"]  # Q9 is a flag, not a refusal
    q9_flags = [f for f in res["flags"] if f["rule"] == "Q9"]
    assert len(q9_flags) == 2

    named_and_tagged = (
        "// @hexplore 0x00401000\n"
        "// src: EXE\n"
        "void init_renderer(void) {}\n"
    )
    res_clean = lint_source(named_and_tagged)
    assert res_clean["ok"]
    assert res_clean["flags"] == []


def test_lint_source_uses_standards_json(tmp_path: Path) -> None:
    std_path = tmp_path / "standards.json"
    std_path.write_text(
        json.dumps(
            {
                "version": "1.0.0",
                "rules": [
                    {
                        "id": "Q3",
                        "kind": "refuse",
                        "title": "No leftovers",
                        "text": "Custom text",
                        "fix": "Custom Q3 fix.",
                    }
                ],
            }
        ),
        encoding="utf-8",
    )
    res = lint_source("// src: EXE\nvoid f(void) { undefined4 x; }\n", standards=std_path)
    assert not res["ok"]
    assert res["refused"][0]["fix"] == "Custom Q3 fix."
