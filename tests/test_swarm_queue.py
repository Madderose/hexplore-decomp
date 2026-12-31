"""Tests for tools/swarm_queue.py and tools/compare_builds.py."""

from __future__ import annotations

import json
import os
import subprocess
from datetime import datetime, timedelta, timezone
from pathlib import Path

import pytest

import compare_builds
import swarm_queue


# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------


def _run_sq(root: Path, *args: str) -> tuple[int, str]:
    """Run swarm_queue.main capturing stdout."""
    from io import StringIO
    from contextlib import redirect_stdout

    buf = StringIO()
    with redirect_stdout(buf):
        code = swarm_queue.main(["--root", str(root), *args])
    return code, buf.getvalue()


def _seed_index(root: Path, items: list[dict]) -> Path:
    idx = root / "build" / "function_index.json"
    idx.parent.mkdir(parents=True, exist_ok=True)
    idx.write_text(json.dumps(items), encoding="utf-8")
    return idx


def _git(repo: Path, *args: str) -> str:
    env = os.environ.copy()
    env.setdefault("GIT_AUTHOR_NAME", "Test")
    env.setdefault("GIT_AUTHOR_EMAIL", "test@example.com")
    env.setdefault("GIT_COMMITTER_NAME", "Test")
    env.setdefault("GIT_COMMITTER_EMAIL", "test@example.com")
    proc = subprocess.run(
        ["git", "-C", str(repo), *args],
        check=True,
        capture_output=True,
        text=True,
        env=env,
    )
    return proc.stdout.strip()


def _init_repo(tmp_path: Path) -> tuple[Path, str]:
    repo = tmp_path / "repo"
    repo.mkdir()
    _git(repo, "init", "-b", "main")
    (repo / "include").mkdir()
    (repo / "src" / "staging").mkdir(parents=True)
    (repo / "build").mkdir()
    (repo / "include" / "Types.h").write_text(
        "struct Foo { int x; };\n", encoding="utf-8"
    )
    (repo / "src" / "staging" / "fun_00401000.cpp").write_text(
        '#include "types.h"\nint fun_00401000(Foo *f) { return f->x; }\n',
        encoding="utf-8",
    )
    (repo / "src" / "staging" / "fun_00402000.cpp").write_text(
        "int fun_00402000(int a) { return a + 1; }\n",
        encoding="utf-8",
    )
    units = {
        "note": "test",
        "totals": {"units": 2, "functions": 2, "bytes": 48},
        "units": [
            {
                "source": "src/staging/fun_00401000.cpp",
                "compiler": "msvc6",
                "flags": "/O2 /MT",
                "functions": [
                    {"address": "0x00401000", "name": "fun_00401000", "size": 16}
                ],
            },
            {
                "source": "src/staging/fun_00402000.cpp",
                "compiler": "msvc6",
                "flags": "/O2 /MT",
                "functions": [
                    {"address": "0x00402000", "name": "fun_00402000", "size": 32}
                ],
            },
        ],
    }
    (repo / "build" / "units.json").write_text(
        json.dumps(units, indent=2) + "\n", encoding="utf-8"
    )
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "initial")
    return repo, _git(repo, "rev-parse", "HEAD")


# ---------------------------------------------------------------------------
# swarm_queue tests
# ---------------------------------------------------------------------------


def test_queue_init_skips_thunks_and_is_idempotent(tmp_path: Path) -> None:
    _seed_index(
        tmp_path,
        [
            {"address": "0x00401000", "size": 40, "section": ".text", "kind": "func", "name": "big_leaf", "callees_count": 0},
            {"address": "0x00401100", "size": 20, "section": ".text", "kind": "func", "name": "caller", "callees_count": 2},
            {"address": "0x00401200", "size": 5, "section": ".text", "kind": "thunk", "name": "thunk_a"},
        ],
    )
    code, out = _run_sq(tmp_path, "init")
    assert code == 0
    res = json.loads(out)
    assert res["inserted"] == 2
    assert res["skipped_thunks"] == 1
    assert res["total"] == 2

    # Re-running is idempotent.
    code, out2 = _run_sq(tmp_path, "init")
    assert code == 0
    res2 = json.loads(out2)
    assert res2["inserted"] == 0
    assert res2["total"] == 2

    # --include-thunks adds the thunk.
    code, out3 = _run_sq(tmp_path, "init", "--include-thunks")
    assert code == 0
    assert json.loads(out3)["inserted"] == 1


def test_queue_claim_priority_max_size_address_and_conflict(tmp_path: Path) -> None:
    _seed_index(
        tmp_path,
        [
            {"address": "0x00401000", "size": 40, "section": ".text", "kind": "func", "name": "leaf_40", "callees_count": 0},
            {"address": "0x00401100", "size": 20, "section": ".text", "kind": "func", "name": "caller_120", "callees_count": 2},
            {"address": "0x00401200", "size": 10, "section": ".text", "kind": "func", "name": "tiny_leaf", "callees_count": 0},
        ],
    )
    _run_sq(tmp_path, "init")

    # Priority order: tiny_leaf (10) -> leaf_40 (40) -> caller_120 (120)
    code, out = _run_sq(tmp_path, "claim", "--agent", "a1", "--json")
    assert code == 0
    data = json.loads(out)
    assert data["already_yours"] is False
    assert data["claim"]["address"] == "0x00401200"

    # Re-claiming same address by same agent returns already_yours: true
    code, out = _run_sq(
        tmp_path, "claim", "--agent", "a1", "--address", "0x00401200", "--json"
    )
    assert code == 0
    data_again = json.loads(out)
    assert data_again["already_yours"] is True
    assert data_again["claim"]["id"] == data["claim"]["id"]

    # Conflict by second agent exits non-zero
    code, out = _run_sq(
        tmp_path, "claim", "--agent", "a2", "--address", "0x00401200", "--json"
    )
    assert code == 1
    assert json.loads(out)["claim"] is None

    # --max-size filters out leaf_40 (40) and caller_120 (120) -> {"claim": null}
    code, out = _run_sq(
        tmp_path, "claim", "--agent", "a2", "--max-size", "15", "--json"
    )
    assert code == 0
    assert json.loads(out) == {"claim": None}

    # Next claim picks leaf_40 (priority 40 < caller_120's 120)
    code, out = _run_sq(tmp_path, "claim", "--agent", "a2", "--json")
    assert code == 0
    assert json.loads(out)["claim"]["address"] == "0x00401000"


def test_queue_ttl_expiry_and_release_expired(tmp_path: Path) -> None:
    _seed_index(
        tmp_path,
        [{"address": "0x00401000", "size": 16, "section": ".text", "kind": "func", "name": "fn"}],
    )
    _run_sq(tmp_path, "init")
    _run_sq(tmp_path, "claim", "--agent", "a1", "--ttl-minutes", "60", "--json")

    # Force expires_at into the past directly in SQLite.
    db_path = tmp_path / "local" / "queue.db"
    conn = swarm_queue.connect_db(db_path)
    past = (datetime.now(timezone.utc) - timedelta(minutes=5)).isoformat(
        timespec="microseconds"
    )
    conn.execute("UPDATE claims SET expires_at = ?", (past,))
    conn.close()

    code, out = _run_sq(tmp_path, "release-expired", "--json")
    assert code == 0
    assert json.loads(out)["expired"] == 1

    # Now agent a2 can claim it.
    code, out = _run_sq(tmp_path, "claim", "--agent", "a2", "--json")
    assert code == 0
    assert json.loads(out)["claim"]["agent"] == "a2"


def test_queue_giveup_reopens_then_gives_up_on_third_attempt(tmp_path: Path) -> None:
    _seed_index(
        tmp_path,
        [{"address": "0x00401000", "size": 32, "section": ".text", "kind": "func", "name": "tricky"}],
    )
    _run_sq(tmp_path, "init")
    best = tmp_path / "attempt.cpp"
    best.write_text("int tricky() { return 0; }\n", encoding="utf-8")

    for attempt in (1, 2):
        code, out = _run_sq(tmp_path, "claim", "--agent", "a1", "--json")
        assert code == 0
        cid = json.loads(out)["claim"]["id"]
        code, out = _run_sq(
            tmp_path,
            "giveup",
            "--claim",
            str(cid),
            "--category",
            "regalloc",
            "--reason",
            f"diff {attempt}",
            "--best-code",
            str(best),
            "--json",
        )
        assert code == 0
        res = json.loads(out)
        assert res["attempts"] == attempt
        assert res["function_status"] == "open"

    # Third attempt marks given_up
    code, out = _run_sq(tmp_path, "claim", "--agent", "a2", "--json")
    assert code == 0
    cid = json.loads(out)["claim"]["id"]
    code, out = _run_sq(
        tmp_path,
        "giveup",
        "--claim",
        str(cid),
        "--category",
        "regalloc",
        "--reason",
        "diff 3",
        "--json",
    )
    assert code == 0
    res = json.loads(out)
    assert res["attempts"] == 3
    assert res["function_status"] == "given_up"

    # Auto-claim skips given_up functions
    code, out = _run_sq(tmp_path, "claim", "--agent", "a3", "--json")
    assert code == 0
    assert json.loads(out) == {"claim": None}


def test_queue_submit_status_and_export_progress(tmp_path: Path) -> None:
    _seed_index(
        tmp_path,
        [
            {"address": "0x00401000", "size": 24, "section": ".text", "kind": "func", "name": "fn_a"},
            {"address": "0x00402000", "size": 76, "section": ".text", "kind": "func", "name": "fn_b"},
        ],
    )
    _run_sq(tmp_path, "init")

    src_cpp = tmp_path / "candidate.cpp"
    src_cpp.write_text("int fn_a() { return 42; }\n", encoding="utf-8")

    code, out = _run_sq(tmp_path, "claim", "--agent", "helium-1", "--json")
    assert code == 0
    cid = json.loads(out)["claim"]["id"]

    code, out = _run_sq(
        tmp_path,
        "submit",
        "--claim",
        str(cid),
        "--source",
        str(src_cpp),
        "--model",
        "gemini-helium",
        "--skip-verify-for-test",
        "--json",
    )
    assert code == 0
    sub_res = json.loads(out)
    assert sub_res["ok"] is True
    assert sub_res["unit"] == "src/staging/fun_00401000.cpp"
    assert (tmp_path / "src/staging/fun_00401000.cpp").read_text(
        encoding="utf-8"
    ) == "int fn_a() { return 42; }\n"

    units_doc = json.loads((tmp_path / "build" / "units.json").read_text(encoding="utf-8"))
    assert units_doc["totals"] == {"units": 1, "functions": 1, "bytes": 24}
    assert units_doc["units"][0]["functions"][0]["address"] == "0x00401000"

    code, st_out = _run_sq(tmp_path, "status", "--json")
    assert code == 0
    st = json.loads(st_out)
    assert st["total"] == 2
    assert st["matched"] == 1
    assert st["open"] == 1
    assert st["matched_bytes"] == 24
    assert st["total_bytes"] == 100
    assert st["agents"]["helium-1"] == {
        "matched": 1,
        "matched_bytes": 24,
        "active_claims": 0,
    }

    code, _ = _run_sq(tmp_path, "export-progress", "--out", "PROGRESS.md")
    assert code == 0
    md = (tmp_path / "PROGRESS.md").read_text(encoding="utf-8")
    assert "Matched under rules" in md
    assert "Bytes matched" in md
    assert "helium-1" in md
    assert "24 / 100" in md


# ---------------------------------------------------------------------------
# compare_builds tests
# ---------------------------------------------------------------------------


def test_code_only_strips_comments_preserves_literals() -> None:
    sample = r'''
    // line comment \
    continued comment
    const char *s = "http://example.com /* not a comment */ \"quoted\"";
    char c = '/'; /* block
       comment */
    int   x   =  1  +  \
        2;

    '''
    cleaned = compare_builds.code_only(sample)
    assert "line comment" not in cleaned
    assert "continued comment" not in cleaned
    assert "block" not in cleaned
    assert '"http://example.com /* not a comment */ \\"quoted\\""' in cleaned
    assert "char c = '/';" in cleaned
    assert "int x = 1 + 2;" in cleaned
    assert "\n\n" not in cleaned


def test_include_graph_case_insensitive_tail_match(tmp_path: Path) -> None:
    (tmp_path / "include" / "core").mkdir(parents=True)
    (tmp_path / "src").mkdir(parents=True)
    hdr = "include/core/EngineTypes.h"
    src = "src/main.cpp"
    (tmp_path / hdr).write_text("struct E {};\n", encoding="utf-8")
    (tmp_path / src).write_text('#include "CORE/enginetypes.h"\n', encoding="utf-8")

    graph = compare_builds.include_graph(tmp_path, [hdr, src])
    assert graph[src] == {hdr}
    assert graph[hdr] == set()


def test_tree_files_detects_symlink(tmp_path: Path) -> None:
    real = tmp_path / "real.txt"
    real.write_text("hello", encoding="utf-8")
    link = tmp_path / "link.txt"
    link.symlink_to(real)

    files = compare_builds.tree_files(tmp_path)
    assert len(files["real.txt"]) == 64
    assert files["link.txt"] == "not a regular file"


def test_plan_comment_only_edit_skips_build(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    p = repo / "src" / "staging" / "fun_00402000.cpp"
    p.write_text(
        "// added comment\nint fun_00402000(int a) { /* hi */ return   a + 1; }\n",
        encoding="utf-8",
    )
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "comments only")
    head = _git(repo, "rev-parse", "HEAD")

    plan = compare_builds.compute_plan(repo, base, head)
    assert plan["problems"] == []
    assert plan["build"] is False
    assert plan["shards"] == []


def test_plan_code_edit_schedules_unit_and_includer(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    (repo / "include" / "Types.h").write_text(
        "struct Foo { int x; int y; };\n", encoding="utf-8"
    )
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "change header")
    head = _git(repo, "rev-parse", "HEAD")

    plan = compare_builds.compute_plan(repo, base, head)
    assert plan["problems"] == []
    assert plan["build"] is True
    scheduled = [u["source"] for shard in plan["shards"] for u in shard]
    assert scheduled == ["src/staging/fun_00401000.cpp"]


def test_plan_forbidden_path_untrusted_vs_trusted(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    (repo / "tools").mkdir()
    (repo / "tools" / "helper.py").write_text("print(1)\n", encoding="utf-8")
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "add tool")
    head = _git(repo, "rev-parse", "HEAD")

    untrusted = compare_builds.compute_plan(repo, base, head, trusted=False)
    assert untrusted["problems"]
    assert any("tools/helper.py" in p for p in untrusted["problems"])

    trusted = compare_builds.compute_plan(repo, base, head, trusted=True)
    assert trusted["problems"] == []


def test_plan_rejects_symlink(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    (repo / "src" / "staging" / "bad_link.cpp").symlink_to("fun_00401000.cpp")
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "add symlink")
    head = _git(repo, "rev-parse", "HEAD")

    plan = compare_builds.compute_plan(repo, base, head)
    assert any("symlink" in p for p in plan["problems"])


def test_plan_rejects_dropped_or_shrunk_function_in_units_json(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    units_path = repo / "build" / "units.json"
    doc = json.loads(units_path.read_text(encoding="utf-8"))
    # Drop fun_00402000 and shrink fun_00401000 from 16 -> 8
    doc["units"] = [
        {
            "source": "src/staging/fun_00401000.cpp",
            "compiler": "msvc6",
            "flags": "/O2 /MT",
            "functions": [
                {"address": "0x00401000", "name": "fun_00401000", "size": 8}
            ],
        }
    ]
    units_path.write_text(json.dumps(doc, indent=2) + "\n", encoding="utf-8")
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "drop and shrink")
    head = _git(repo, "rev-parse", "HEAD")

    plan = compare_builds.compute_plan(repo, base, head)
    assert any("dropped" in p and "0x00402000" in p for p in plan["problems"])
    assert any("shrunk" in p and "0x00401000" in p for p in plan["problems"])


def test_plan_rejects_duplicate_address_per_unit(tmp_path: Path) -> None:
    repo, base = _init_repo(tmp_path)
    units_path = repo / "build" / "units.json"
    doc = json.loads(units_path.read_text(encoding="utf-8"))
    doc["units"][0]["functions"].append(
        {"address": "0x00401000", "name": "fun_00401000_dup", "size": 16}
    )
    units_path.write_text(json.dumps(doc, indent=2) + "\n", encoding="utf-8")
    _git(repo, "add", "-A")
    _git(repo, "commit", "-m", "dup addr")
    head = _git(repo, "rev-parse", "HEAD")

    plan = compare_builds.compute_plan(repo, base, head)
    assert any("duplicate" in p and "0x00401000" in p for p in plan["problems"])


def test_queue_submit_rejected_by_hexcheck_records_attempt(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    import sys
    import types

    fake_hexcheck = types.SimpleNamespace(
        check_candidate=lambda src, pack, exe: {
            "verdict": "REFUSED",
            "category": "Q3",
            "reason": "leftover uVar1",
        }
    )
    monkeypatch.setitem(sys.modules, "hexcheck", fake_hexcheck)

    _seed_index(
        tmp_path,
        [{"address": "0x00401000", "size": 16, "section": ".text", "kind": "func", "name": "fn"}],
    )
    _run_sq(tmp_path, "init")
    src_cpp = tmp_path / "bad.cpp"
    src_cpp.write_text("int fn() { int uVar1 = 0; return uVar1; }\n", encoding="utf-8")
    _, claim_out = _run_sq(tmp_path, "claim", "--agent", "a1", "--json")
    cid = json.loads(claim_out)["claim"]["id"]

    code, out = _run_sq(
        tmp_path, "submit", "--claim", str(cid), "--source", str(src_cpp), "--json"
    )
    assert code == 1
    res = json.loads(out)
    assert res["ok"] is False
    assert res["verdict"] == "REFUSED"

    _, st_out = _run_sq(tmp_path, "status", "--json")
    st = json.loads(st_out)
    assert st["matched"] == 0
    assert st["claimed"] == 1

    conn = swarm_queue.connect_db(tmp_path / "local" / "queue.db")
    count = conn.execute("SELECT COUNT(*) FROM attempts").fetchone()[0]
    conn.close()
    assert count == 1


def test_report_exit_codes(tmp_path: Path) -> None:
    plan_ok = tmp_path / "plan_ok.json"
    plan_ok.write_text(
        json.dumps(
            {
                "base_sha": "a" * 40,
                "head_sha": "b" * 40,
                "problems": [],
                "build": True,
                "shards": [[{"source": "src/staging/fun_00401000.cpp"}]],
                "changed_files": ["src/staging/fun_00401000.cpp"],
            }
        ),
        encoding="utf-8",
    )
    res_match = tmp_path / "res_match.json"
    res_match.write_text(
        json.dumps(
            {
                "functions": [
                    {
                        "unit": "src/staging/fun_00401000.cpp",
                        "name": "fun_00401000",
                        "status": "match",
                        "detail": "ok",
                    }
                ],
                "mismatches": [],
                "errors": [],
            }
        ),
        encoding="utf-8",
    )
    summary = tmp_path / "summary.md"
    assert (
        compare_builds.main(
            ["report", "--plan", str(plan_ok), str(res_match), "--summary", str(summary)]
        )
        == 0
    )
    assert "PASS" in summary.read_text(encoding="utf-8")

    # Mismatch fails
    res_bad = tmp_path / "res_bad.json"
    res_bad.write_text(
        json.dumps(
            {
                "functions": [
                    {
                        "unit": "src/staging/fun_00401000.cpp",
                        "name": "fun_00401000",
                        "status": "mismatch",
                        "detail": "bytes differ",
                    }
                ],
                "mismatches": [],
                "errors": [],
            }
        ),
        encoding="utf-8",
    )
    assert compare_builds.main(["report", "--plan", str(plan_ok), str(res_bad)]) == 1

    # Plan problems fail
    plan_bad = tmp_path / "plan_bad.json"
    plan_bad.write_text(
        json.dumps(
            {
                "base_sha": "a" * 40,
                "head_sha": "b" * 40,
                "problems": ["disallowed path: foo.py"],
                "build": False,
                "shards": [],
                "changed_files": ["foo.py"],
            }
        ),
        encoding="utf-8",
    )
    assert compare_builds.main(["report", "--plan", str(plan_bad)]) == 1


def test_units_invariants_trusted_boundary_merge() -> None:
    base_doc = {
        "units": [
            {
                "source": "src/staging/fun_00416d60.c",
                "functions": [{"address": "0x00416d60", "size": 6}],
            }
        ]
    }
    head_doc = {
        "units": [
            {
                "source": "src/staging/fun_00416d50.c",
                "functions": [{"address": "0x00416d50", "size": 22}],
            }
        ]
    }
    untrusted_probs = compare_builds._check_units_invariants(base_doc, head_doc, trusted=False)
    assert any("dropped previously listed function 0x00416d60" in p for p in untrusted_probs)
    assert compare_builds._check_units_invariants(base_doc, head_doc, trusted=True) == []
