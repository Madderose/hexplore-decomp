"""Build translation units and match them against a target Hexplore PE32 image."""

from __future__ import annotations

import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import shlex
import sys
import tempfile
from typing import Any

import compiler
from compare import Coff, Pe, compare
from function_spans import FunctionSpans, address_number

NEED = 12

_REPO_ROOT = Path(__file__).resolve().parent.parent
_DEFAULT_IMAGE_CHECK = _REPO_ROOT / "build" / "image_check.json"


def image_ok(pe: Pe, check_path: str | Path | None = None) -> tuple[bool, int, int]:
    """Validate ``pe`` against SHA-256 probes stored in ``image_check.json``."""
    path = Path(check_path) if check_path is not None else _DEFAULT_IMAGE_CHECK
    data = json.loads(path.read_text(encoding="utf-8"))
    probes = data.get("probes") or []
    if data.get("status") == "pending_binary" or not probes:
        return (False, 0, 0)

    matched = 0
    for probe in probes:
        if isinstance(probe, dict):
            addr = address_number(probe["address"])
            size = int(probe["size"])
            expected_digest = str(probe["sha256"]).lower()
        else:
            addr = address_number(probe[0])
            size = int(probe[1])
            expected_digest = str(probe[2]).lower()
        try:
            actual = pe.read(addr, size)
        except ValueError:
            continue
        if hashlib.sha256(actual).hexdigest().lower() == expected_digest:
            matched += 1

    need = min(NEED, len(probes))
    return (matched >= need, matched, len(probes))


def recipe_names(units: list[dict[str, Any]]) -> dict[str, int]:
    """Return a mapping of uniquely bound symbol names to integer addresses."""
    seen: dict[str, set[int]] = defaultdict(set)
    for unit in units:
        for entry in unit.get("functions") or []:
            if "symbol" in entry and "address" in entry:
                addr = address_number(entry["address"])
                seen[entry["symbol"]].add(addr)
                for alias in entry.get("fold_aliases") or []:
                    if isinstance(alias, str):
                        seen[alias].add(addr)
        for entry in unit.get("bindings") or []:
            if "symbol" in entry and "address" in entry:
                seen[entry["symbol"]].add(address_number(entry["address"]))
        symbols = unit.get("symbols")
        if isinstance(symbols, dict):
            for name, addr in symbols.items():
                seen[name].add(address_number(addr))
    return {name: next(iter(addrs)) for name, addrs in seen.items() if len(addrs) == 1}


def check_unit(
    unit: dict[str, Any],
    pe: Pe,
    spans: FunctionSpans | None,
    scratch: str | Path,
    names: dict[str, int] | None = None,
) -> dict[str, Any]:
    """Compile a single unit and compare its functions against ``pe``."""
    source = unit["source"]
    functions = unit.get("functions") or []
    compiler_name = unit.get("compiler", "msvc4")
    tool_name = unit.get("tool", "wcl386" if compiler_name == "watcom" else "cl")
    raw_flags = unit.get("flags") or []
    flags = shlex.split(raw_flags) if isinstance(raw_flags, str) else list(raw_flags)
    inc_dir = _REPO_ROOT / "include"

    scratch_dir = Path(scratch)
    scratch_dir.mkdir(parents=True, exist_ok=True)
    obj_path = scratch_dir / f"{Path(source).stem}.obj"

    src_abs = str(_REPO_ROOT / source)
    if tool_name in ("wcc386", "wcl386"):
        cmd_args = [f"-fo={obj_path}", f"-i={inc_dir}", *flags, src_abs]
    else:
        cmd_args = ["/c", "/nologo", f"/Fo{obj_path}", f"/I{inc_dir}", *flags, src_abs]

    try:
        rc = compiler.run(tool_name, compiler_name, cmd_args)
    except Exception as exc:
        return {
            "source": source,
            "functions": len(functions),
            "bytes": 0,
            "status": "compile_error",
            "matched_functions": 0,
            "matched_bytes": 0,
            "mismatches": [],
            "data_warnings": [],
            "error": str(exc),
        }

    if rc != 0 or not obj_path.is_file():
        return {
            "source": source,
            "functions": len(functions),
            "bytes": 0,
            "status": "compile_error",
            "matched_functions": 0,
            "matched_bytes": 0,
            "mismatches": [],
            "data_warnings": [],
        }

    coff = Coff(obj_path)
    norm_functions = []
    for fn in functions:
        entry = dict(fn)
        if "symbol" not in entry and "name" in entry:
            entry["symbol"] = entry["name"]
        norm_functions.append(entry)
    manifest = {
        "symbols": unit.get("symbols") or {},
        "functions": norm_functions,
    }
    reports = compare(coff, pe, manifest, spans=spans, names=names)
    total_bytes = sum(r["size"] for r in reports)
    matched_reports = [r for r in reports if r["verdict"] == "match"]
    matched_bytes = sum(r["size"] for r in matched_reports)
    mismatches = [r for r in reports if r["verdict"] != "match"]
    data_warnings = [w for r in reports for w in r["warnings"]]

    return {
        "source": source,
        "functions": len(reports),
        "bytes": total_bytes,
        "status": "match" if not mismatches else "wip",
        "matched_functions": len(matched_reports),
        "matched_bytes": matched_bytes,
        "mismatches": mismatches,
        "data_warnings": data_warnings,
    }


def _main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Build and match Hexplore units.")
    parser.add_argument("--image", required=True, help="Path to hexplore.exe")
    parser.add_argument("--jobs", type=int, default=1, help="Parallel build jobs")
    parser.add_argument("--only", help="Only build units whose source contains TEXT")
    parser.add_argument("--every", type=int, default=1, help="Build every K-th unit")
    parser.add_argument("--limit", type=int, help="Maximum number of units to build")
    parser.add_argument("--out", help="Optional JSON output path for results")
    parser.add_argument(
        "--recipe",
        default="build/units.json",
        help="Path to units recipe JSON (default: build/units.json)",
    )
    parser.add_argument(
        "--image-check",
        default="build/image_check.json",
        help="Path to image_check.json (default: build/image_check.json)",
    )
    parser.add_argument(
        "--function-index",
        default="build/function_index.json",
        help="Path to function_index.json (default: build/function_index.json)",
    )
    args = parser.parse_args(argv)

    pe = Pe(args.image)
    ok, matched_probes, total_probes = image_ok(pe, args.image_check)
    if not ok:
        print(
            f"Image check failed ({matched_probes}/{total_probes} probes matched) "
            f"against {args.image_check}"
        )
        return 3

    recipe_data = json.loads(Path(args.recipe).read_text(encoding="utf-8"))
    all_units = recipe_data.get("units", []) if isinstance(recipe_data, dict) else recipe_data
    names = recipe_names(all_units)

    selected = list(all_units)
    if args.only:
        selected = [u for u in selected if args.only in u.get("source", "")]
    if args.every > 1:
        selected = selected[:: args.every]
    if args.limit is not None:
        selected = selected[: args.limit]

    index_path = Path(args.function_index)
    spans: FunctionSpans | None = None
    if index_path.is_file():
        index_data = json.loads(index_path.read_text(encoding="utf-8"))
        if index_data:
            spans = FunctionSpans.from_index(pe, index_path)

    with tempfile.TemporaryDirectory(prefix="hexplore-match-") as tmp_dir:
        if args.jobs > 1 and len(selected) > 1:
            with ThreadPoolExecutor(max_workers=args.jobs) as pool:
                futures = [
                    pool.submit(
                        check_unit,
                        unit,
                        pe,
                        spans,
                        Path(tmp_dir) / f"unit_{idx}",
                        names,
                    )
                    for idx, unit in enumerate(selected)
                ]
                results = [f.result() for f in futures]
        else:
            results = [
                check_unit(unit, pe, spans, Path(tmp_dir) / f"unit_{idx}", names)
                for idx, unit in enumerate(selected)
            ]

    total_funcs = sum(r["functions"] for r in results)
    matched_funcs = sum(r["matched_functions"] for r in results)
    total_bytes = sum(r["bytes"] for r in results)
    matched_bytes = sum(r["matched_bytes"] for r in results)
    all_match = all(r["status"] == "match" for r in results)

    summary = {
        "units": len(results),
        "matched_units": sum(1 for r in results if r["status"] == "match"),
        "functions": total_funcs,
        "matched_functions": matched_funcs,
        "bytes": total_bytes,
        "matched_bytes": matched_bytes,
        "results": results,
    }

    if args.out:
        Path(args.out).write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")

    print(
        f"units {summary['matched_units']}/{summary['units']}, "
        f"functions {matched_funcs}/{total_funcs}, "
        f"bytes {matched_bytes}/{total_bytes}"
    )
    return 0 if all_match else 1


if __name__ == "__main__":
    sys.exit(_main())
