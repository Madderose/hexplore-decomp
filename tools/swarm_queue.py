#!/usr/bin/env python3
"""Local SQLite work coordinator for parallel Hexplore matching decompilation agents.

Modeled on f4decomp.com's claim/submit/giveup queue for multi-agent swarms.
"""

from __future__ import annotations

import argparse
import fcntl
import json
import os
import shlex
import shutil
import sqlite3
import sys
import tempfile
from datetime import datetime, timedelta, timezone
from pathlib import Path
from typing import Any

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DB = "local/queue.db"
DEFAULT_INDEX = "build/function_index.json"
DEFAULT_UNITS = "build/units.json"
DEFAULT_LOCK = "local/units.json.lock"
DEFAULT_PROGRESS = "PROGRESS.md"

SCHEMA_SQL = """
CREATE TABLE IF NOT EXISTS functions (
    address TEXT PRIMARY KEY,
    size INTEGER NOT NULL,
    section TEXT,
    kind TEXT,
    name TEXT,
    priority INTEGER NOT NULL,
    status TEXT NOT NULL DEFAULT 'open',
    matched_unit TEXT,
    matched_by TEXT,
    matched_model TEXT,
    matched_at TEXT,
    rule_flags TEXT
);

CREATE TABLE IF NOT EXISTS claims (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    address TEXT NOT NULL REFERENCES functions(address),
    agent TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 'active',
    claimed_at TEXT NOT NULL,
    expires_at TEXT NOT NULL,
    finished_at TEXT
);

CREATE TABLE IF NOT EXISTS attempts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    address TEXT NOT NULL REFERENCES functions(address),
    agent TEXT NOT NULL,
    category TEXT,
    reason TEXT,
    best_code TEXT,
    created_at TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_functions_status_priority
    ON functions(status, priority, size, address);
CREATE INDEX IF NOT EXISTS idx_claims_address_status
    ON claims(address, status);
CREATE INDEX IF NOT EXISTS idx_claims_status_expires
    ON claims(status, expires_at);
CREATE INDEX IF NOT EXISTS idx_attempts_address
    ON attempts(address);
"""


def now_utc() -> datetime:
    return datetime.now(timezone.utc)


def fmt_ts(dt: datetime) -> str:
    return dt.astimezone(timezone.utc).isoformat(timespec="microseconds")


def norm_addr(addr: str) -> str:
    raw = str(addr).strip().lower()
    if raw.startswith("0x"):
        raw = raw[2:]
    value = int(raw, 16)
    return f"0x{value:08x}"


def addr_hex(addr: str) -> str:
    return norm_addr(addr)[2:]


def resolve_path(root: Path, value: str) -> Path:
    p = Path(value)
    return p if p.is_absolute() else (root / p)


def connect_db(db_path: Path) -> sqlite3.Connection:
    db_path.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(str(db_path), timeout=30.0, isolation_level=None)
    conn.row_factory = sqlite3.Row
    conn.execute("PRAGMA journal_mode=WAL;")
    conn.execute("PRAGMA foreign_keys=ON;")
    conn.execute("PRAGMA busy_timeout=30000;")
    return conn


def ensure_schema(conn: sqlite3.Connection) -> None:
    conn.executescript(SCHEMA_SQL)


def expire_stale_claims(conn: sqlite3.Connection, now_iso: str) -> int:
    rows = conn.execute(
        "SELECT id, address FROM claims WHERE status = 'active' AND expires_at <= ?",
        (now_iso,),
    ).fetchall()
    if not rows:
        return 0

    claim_ids = [row["id"] for row in rows]
    addresses = sorted({row["address"] for row in rows})

    conn.executemany(
        "UPDATE claims SET status = 'expired', finished_at = ? WHERE id = ?",
        [(now_iso, cid) for cid in claim_ids],
    )
    for addr in addresses:
        still_active = conn.execute(
            "SELECT 1 FROM claims WHERE address = ? AND status = 'active' LIMIT 1",
            (addr,),
        ).fetchone()
        if not still_active:
            conn.execute(
                "UPDATE functions SET status = 'open' WHERE address = ? AND status = 'claimed'",
                (addr,),
            )
    return len(claim_ids)


def row_to_claim_dict(row: sqlite3.Row) -> dict[str, Any]:
    return {
        "id": row["id"],
        "address": row["address"],
        "agent": row["agent"],
        "status": row["status"],
        "claimed_at": row["claimed_at"],
        "expires_at": row["expires_at"],
        "finished_at": row["finished_at"],
        "size": row["size"],
        "section": row["section"],
        "kind": row["kind"],
        "name": row["name"],
        "priority": row["priority"],
    }


def _default_units_doc() -> dict[str, Any]:
    return {
        "note": "Hexplore matching decompilation build recipe (modeled on fnv_decomp/f4_decomp).",
        "totals": {"units": 0, "functions": 0, "bytes": 0},
        "units": [],
    }


def recompute_units_totals(doc: dict[str, Any]) -> dict[str, int]:
    units = doc.get("units", [])
    total_units = len(units)
    total_functions = 0
    total_bytes = 0
    for unit in units:
        fns = unit.get("functions", [])
        total_functions += len(fns)
        total_bytes += sum(int(fn.get("size", 0)) for fn in fns)
    totals = {
        "units": total_units,
        "functions": total_functions,
        "bytes": total_bytes,
    }
    doc["totals"] = totals
    return totals


def update_units_json_atomic(
    root: Path,
    unit_rel: str,
    compiler: str,
    flags: str | list[str],
    fn_address: str,
    fn_name: str,
    fn_size: int,
    fn_symbol: str | None = None,
    symbols: dict[str, str] | None = None,
) -> dict[str, int]:
    units_path = root / DEFAULT_UNITS
    lock_path = root / DEFAULT_LOCK
    units_path.parent.mkdir(parents=True, exist_ok=True)
    lock_path.parent.mkdir(parents=True, exist_ok=True)

    addr_norm = norm_addr(fn_address)
    flags_list = shlex.split(flags) if isinstance(flags, str) else list(flags)

    with open(lock_path, "a+", encoding="utf-8") as lock_file:
        fcntl.flock(lock_file.fileno(), fcntl.LOCK_EX)
        try:
            if units_path.exists():
                doc = json.loads(units_path.read_text(encoding="utf-8"))
            else:
                doc = _default_units_doc()

            units: list[dict[str, Any]] = doc.setdefault("units", [])
            entry = None
            for u in units:
                if (u.get("source") or u.get("path")) == unit_rel:
                    entry = u
                    break

            if entry is None:
                entry = {
                    "source": unit_rel,
                    "compiler": compiler,
                    "flags": flags_list,
                    "functions": [],
                }
                units.append(entry)
            else:
                entry["source"] = unit_rel
                entry["compiler"] = compiler
                entry["flags"] = flags_list

            fn_entry = {
                "address": addr_norm,
                "symbol": fn_symbol or fn_name,
                "name": fn_name,
                "size": int(fn_size),
            }
            fns: list[dict[str, Any]] = entry.setdefault("functions", [])
            replaced = False
            for idx, existing in enumerate(fns):
                if norm_addr(existing["address"]) == addr_norm:
                    fns[idx] = fn_entry
                    replaced = True
                    break
            if not replaced:
                fns.append(fn_entry)

            if symbols:
                merged = dict(entry.get("symbols") or {})
                merged.update(symbols)
                entry["symbols"] = dict(sorted(merged.items()))

            totals = recompute_units_totals(doc)
            payload = json.dumps(doc, indent=2) + "\n"

            fd, tmp_name = tempfile.mkstemp(
                dir=str(units_path.parent),
                prefix=".units.",
                suffix=".tmp",
            )
            try:
                with os.fdopen(fd, "w", encoding="utf-8") as tmp_file:
                    tmp_file.write(payload)
                    tmp_file.flush()
                    os.fsync(tmp_file.fileno())
                os.replace(tmp_name, units_path)
            except BaseException:
                if os.path.exists(tmp_name):
                    os.unlink(tmp_name)
                raise

            return totals
        finally:
            fcntl.flock(lock_file.fileno(), fcntl.LOCK_UN)


def compute_status(conn: sqlite3.Connection) -> dict[str, Any]:
    counts = conn.execute(
        """
        SELECT
            COUNT(*) AS total,
            COALESCE(SUM(CASE WHEN status = 'open' THEN 1 ELSE 0 END), 0) AS open,
            COALESCE(SUM(CASE WHEN status = 'claimed' THEN 1 ELSE 0 END), 0) AS claimed,
            COALESCE(SUM(CASE WHEN status = 'matched' THEN 1 ELSE 0 END), 0) AS matched,
            COALESCE(SUM(CASE WHEN status = 'given_up' THEN 1 ELSE 0 END), 0) AS given_up,
            COALESCE(SUM(CASE WHEN status = 'matched' THEN size ELSE 0 END), 0) AS matched_bytes,
            COALESCE(SUM(size), 0) AS total_bytes
        FROM functions
        """
    ).fetchone()

    agents: dict[str, dict[str, int]] = {}
    for row in conn.execute(
        """
        SELECT matched_by AS agent, COUNT(*) AS cnt, COALESCE(SUM(size), 0) AS bytes
        FROM functions
        WHERE status = 'matched' AND matched_by IS NOT NULL
        GROUP BY matched_by
        """
    ):
        agents.setdefault(
            row["agent"], {"matched": 0, "matched_bytes": 0, "active_claims": 0}
        )
        agents[row["agent"]]["matched"] = int(row["cnt"])
        agents[row["agent"]]["matched_bytes"] = int(row["bytes"])

    for row in conn.execute(
        """
        SELECT agent, COUNT(*) AS cnt
        FROM claims
        WHERE status = 'active'
        GROUP BY agent
        """
    ):
        agents.setdefault(
            row["agent"], {"matched": 0, "matched_bytes": 0, "active_claims": 0}
        )
        agents[row["agent"]]["active_claims"] = int(row["cnt"])

    return {
        "total": int(counts["total"]),
        "open": int(counts["open"]),
        "claimed": int(counts["claimed"]),
        "matched": int(counts["matched"]),
        "matched_bytes": int(counts["matched_bytes"]),
        "total_bytes": int(counts["total_bytes"]),
        "given_up": int(counts["given_up"]),
        "agents": dict(sorted(agents.items())),
    }


def _emit(payload: dict[str, Any], as_json: bool, text: str) -> None:
    if as_json:
        print(json.dumps(payload, indent=2))
    else:
        print(text)


def cmd_init(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    index_path = resolve_path(root, args.index)
    data = json.loads(index_path.read_text(encoding="utf-8"))
    if not isinstance(data, list):
        raise ValueError(f"Expected JSON list in {index_path}")

    inserted = 0
    skipped_thunks = 0
    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        conn.execute("BEGIN IMMEDIATE")
        try:
            for item in data:
                kind = item.get("kind")
                if kind == "thunk" and not args.include_thunks:
                    skipped_thunks += 1
                    continue
                address = norm_addr(item["address"])
                size = int(item["size"])
                callees_count = int(item.get("callees_count") or 0)
                priority = size + 50 * callees_count
                cur = conn.execute(
                    """
                    INSERT OR IGNORE INTO functions
                        (address, size, section, kind, name, priority)
                    VALUES (?, ?, ?, ?, ?, ?)
                    """,
                    (
                        address,
                        size,
                        item.get("section"),
                        kind,
                        item.get("name"),
                        priority,
                    ),
                )
                if cur.rowcount:
                    inserted += 1
            conn.execute("COMMIT")
        except BaseException:
            conn.execute("ROLLBACK")
            raise
        total = conn.execute("SELECT COUNT(*) FROM functions").fetchone()[0]
    finally:
        conn.close()

    payload = {
        "inserted": inserted,
        "skipped_thunks": skipped_thunks,
        "total": int(total),
        "db": str(db_path),
    }
    print(json.dumps(payload, indent=2))
    return 0


def cmd_status(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        st = compute_status(conn)
    finally:
        conn.close()

    pct_fn = (100.0 * st["matched"] / st["total"]) if st["total"] else 0.0
    pct_b = (
        (100.0 * st["matched_bytes"] / st["total_bytes"]) if st["total_bytes"] else 0.0
    )
    lines = [
        f"Functions: {st['matched']}/{st['total']} matched ({pct_fn:.1f}%)",
        f"Bytes:     {st['matched_bytes']}/{st['total_bytes']} ({pct_b:.1f}%)",
        f"Open: {st['open']}  Claimed: {st['claimed']}  Given up: {st['given_up']}",
    ]
    if st["agents"]:
        lines.append("Agents:")
        for agent, info in st["agents"].items():
            lines.append(
                f"  - {agent}: {info['matched']} matched ({info['matched_bytes']} B), "
                f"{info['active_claims']} active"
            )
    _emit(st, args.json, "\n".join(lines))
    return 0


def cmd_claim(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    now = now_utc()
    now_iso = fmt_ts(now)
    expires_iso = fmt_ts(now + timedelta(minutes=args.ttl_minutes))

    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        conn.execute("BEGIN IMMEDIATE")
        try:
            expire_stale_claims(conn, now_iso)

            already_yours = False
            if args.address:
                addr = norm_addr(args.address)
                fn_row = conn.execute(
                    "SELECT * FROM functions WHERE address = ?", (addr,)
                ).fetchone()
                if fn_row is None:
                    conn.execute("ROLLBACK")
                    err = {"error": f"Unknown address: {addr}", "claim": None}
                    _emit(err, args.json, err["error"])
                    return 1

                active = conn.execute(
                    """
                    SELECT c.*, f.size, f.section, f.kind, f.name, f.priority
                    FROM claims c
                    JOIN functions f ON f.address = c.address
                    WHERE c.address = ? AND c.status = 'active'
                    LIMIT 1
                    """,
                    (addr,),
                ).fetchone()
                if active is not None:
                    if active["agent"] == args.agent:
                        conn.execute("COMMIT")
                        claim_dict = row_to_claim_dict(active)
                        payload = {"claim": claim_dict, "already_yours": True}
                        _emit(
                            payload,
                            args.json,
                            f"Already claimed by {args.agent}: claim #{claim_dict['id']} {addr}",
                        )
                        return 0
                    conn.execute("ROLLBACK")
                    err = {
                        "error": f"Address {addr} is already claimed by {active['agent']}",
                        "claim": None,
                    }
                    _emit(err, args.json, err["error"])
                    return 1

                if fn_row["status"] == "matched":
                    conn.execute("ROLLBACK")
                    err = {"error": f"Address {addr} is already matched", "claim": None}
                    _emit(err, args.json, err["error"])
                    return 1

                target = fn_row
            else:
                if args.max_size is not None:
                    target = conn.execute(
                        """
                        SELECT * FROM functions
                        WHERE status = 'open' AND size <= ?
                        ORDER BY priority ASC, size ASC, address ASC
                        LIMIT 1
                        """,
                        (int(args.max_size),),
                    ).fetchone()
                else:
                    target = conn.execute(
                        """
                        SELECT * FROM functions
                        WHERE status = 'open'
                        ORDER BY priority ASC, size ASC, address ASC
                        LIMIT 1
                        """
                    ).fetchone()

                if target is None:
                    conn.execute("COMMIT")
                    payload = {"claim": None}
                    _emit(payload, args.json, "No open functions available.")
                    return 0

            cur = conn.execute(
                """
                INSERT INTO claims (address, agent, status, claimed_at, expires_at)
                VALUES (?, ?, 'active', ?, ?)
                """,
                (target["address"], args.agent, now_iso, expires_iso),
            )
            claim_id = cur.lastrowid
            conn.execute(
                "UPDATE functions SET status = 'claimed' WHERE address = ?",
                (target["address"],),
            )
            row = conn.execute(
                """
                SELECT c.*, f.size, f.section, f.kind, f.name, f.priority
                FROM claims c
                JOIN functions f ON f.address = c.address
                WHERE c.id = ?
                """,
                (claim_id,),
            ).fetchone()
            conn.execute("COMMIT")
        except BaseException:
            if conn.in_transaction:
                conn.execute("ROLLBACK")
            raise
    finally:
        conn.close()

    claim_dict = row_to_claim_dict(row)
    payload = {"claim": claim_dict, "already_yours": already_yours}
    _emit(
        payload,
        args.json,
        f"Claimed #{claim_dict['id']} {claim_dict['address']} "
        f"({claim_dict['size']} B, prio {claim_dict['priority']}) for {args.agent}",
    )
    return 0


def _read_verdict(result: Any) -> dict[str, Any]:
    if isinstance(result, dict):
        out = dict(result)
        if not out.get("rule_flags"):
            lint_flags = (out.get("lint") or {}).get("flags") or []
            extracted = [
                item["rule"]
                for item in lint_flags
                if isinstance(item, dict) and "rule" in item
            ]
            if extracted:
                out["rule_flags"] = extracted
        return out
    return {
        "verdict": getattr(result, "verdict", None),
        "reason": getattr(result, "reason", None),
        "category": getattr(result, "category", None),
        "rule_flags": getattr(result, "rule_flags", None)
        or getattr(result, "flags", None),
    }


def _safe_unit_rel(root: Path, unit: str) -> str:
    norm = unit.replace("\\", "/")
    if norm.startswith("/") or ".." in Path(norm).parts:
        raise ValueError(f"Unit path must be relative inside repo root: {unit}")
    dest = (root / norm).resolve()
    root_resolved = root.resolve()
    if root_resolved not in dest.parents:
        raise ValueError(f"Unit path escapes repo root: {unit}")
    return Path(norm).as_posix()


def cmd_submit(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    source_path = Path(args.source).resolve()
    if not source_path.is_file():
        err = {"ok": False, "error": f"Source file not found: {source_path}"}
        _emit(err, args.json, err["error"])
        return 1

    now_iso = fmt_ts(now_utc())
    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        claim = conn.execute(
            """
            SELECT c.*, f.size, f.name, f.status AS fn_status
            FROM claims c
            JOIN functions f ON f.address = c.address
            WHERE c.id = ?
            """,
            (args.claim,),
        ).fetchone()
        if claim is None:
            err = {"ok": False, "error": f"Claim #{args.claim} not found"}
            _emit(err, args.json, err["error"])
            return 1
        if claim["status"] != "active":
            err = {
                "ok": False,
                "error": f"Claim #{args.claim} is not active (status={claim['status']})",
            }
            _emit(err, args.json, err["error"])
            return 1

        rule_flags: list[Any] = []
        matched_flags: str | list[str] = args.flags
        resolved_symbol: str | None = None
        used_symbols: dict[str, str] = {}
        if not args.skip_verify_for_test:
            # Lazy import so swarm_queue works standalone while hexcheck develops in parallel.
            import hexcheck

            if args.pack:
                pack_dir: Path | None = Path(args.pack)
            else:
                auto_pack = root / "local" / "packs" / addr_hex(claim["address"])
                pack_dir = auto_pack if auto_pack.is_dir() else None
            exe_path = Path(args.exe) if args.exe else None
            raw_result = hexcheck.check_candidate(source_path, pack_dir, exe_path)
            verdict_info = _read_verdict(raw_result)
            verdict = verdict_info.get("verdict")
            rule_flags = list(verdict_info.get("rule_flags") or [])
            matched_flags = verdict_info.get("flags") or args.flags
            resolved_symbol = (verdict_info.get("compare") or {}).get("symbol")
            used_symbols = dict(verdict_info.get("symbols_used") or {})
            if verdict != "MATCH":
                source_text = source_path.read_text(encoding="utf-8", errors="replace")
                category = str(verdict_info.get("category") or verdict or "mismatch")
                reason = str(
                    verdict_info.get("reason")
                    or verdict_info.get("message")
                    or f"Verification verdict: {verdict}"
                )
                conn.execute("BEGIN IMMEDIATE")
                try:
                    conn.execute(
                        """
                        INSERT INTO attempts (address, agent, category, reason, best_code, created_at)
                        VALUES (?, ?, ?, ?, ?, ?)
                        """,
                        (
                            claim["address"],
                            claim["agent"],
                            category,
                            reason,
                            source_text,
                            now_iso,
                        ),
                    )
                    conn.execute("COMMIT")
                except BaseException:
                    conn.execute("ROLLBACK")
                    raise
                fail = {
                    "ok": False,
                    "claim_id": int(args.claim),
                    "address": claim["address"],
                    "verdict": verdict,
                    "category": category,
                    "reason": reason,
                    "rule_flags": rule_flags,
                }
                _emit(fail, args.json, f"Submit rejected ({verdict}): {reason}")
                return 1

        if args.unit:
            unit_rel = _safe_unit_rel(root, args.unit)
        else:
            ext = source_path.suffix.lower()
            if ext not in (".c", ".cpp"):
                ext = ".cpp"
            unit_rel = f"src/staging/fun_{addr_hex(claim['address'])}{ext}"

        dest_path = root / unit_rel
        dest_path.parent.mkdir(parents=True, exist_ok=True)
        if source_path.resolve() != dest_path.resolve():
            shutil.copy2(source_path, dest_path)

        fn_name = claim["name"] or f"FUN_{addr_hex(claim['address']).upper()}"
        totals = update_units_json_atomic(
            root=root,
            unit_rel=unit_rel,
            compiler=args.compiler,
            flags=matched_flags,
            fn_address=claim["address"],
            fn_name=fn_name,
            fn_size=int(claim["size"]),
            fn_symbol=resolved_symbol or fn_name,
            symbols=used_symbols,
        )

        rule_flags_json = json.dumps(rule_flags)
        conn.execute("BEGIN IMMEDIATE")
        try:
            cur_claim = conn.execute(
                "SELECT status FROM claims WHERE id = ?", (args.claim,)
            ).fetchone()
            if cur_claim is None or cur_claim["status"] != "active":
                conn.execute("ROLLBACK")
                err = {
                    "ok": False,
                    "error": f"Claim #{args.claim} is no longer active",
                }
                _emit(err, args.json, err["error"])
                return 1

            conn.execute(
                "UPDATE claims SET status = 'completed', finished_at = ? WHERE id = ?",
                (now_iso, args.claim),
            )
            conn.execute(
                """
                UPDATE functions
                SET status = 'matched',
                    matched_unit = ?,
                    matched_by = ?,
                    matched_model = ?,
                    matched_at = ?,
                    rule_flags = ?
                WHERE address = ?
                """,
                (
                    unit_rel,
                    claim["agent"],
                    args.model,
                    now_iso,
                    rule_flags_json,
                    claim["address"],
                ),
            )
            conn.execute("COMMIT")
        except BaseException:
            if conn.in_transaction:
                conn.execute("ROLLBACK")
            raise
    finally:
        conn.close()

    payload = {
        "ok": True,
        "claim_id": int(args.claim),
        "address": claim["address"],
        "unit": unit_rel,
        "matched_by": claim["agent"],
        "matched_model": args.model,
        "matched_at": now_iso,
        "rule_flags": rule_flags,
        "totals": totals,
    }
    _emit(
        payload,
        args.json,
        f"Matched {claim['address']} -> {unit_rel} (by {claim['agent']})",
    )
    return 0


def cmd_giveup(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    now_iso = fmt_ts(now_utc())
    best_code = None
    if args.best_code:
        bc_path = Path(args.best_code)
        if bc_path.is_file():
            best_code = bc_path.read_text(encoding="utf-8", errors="replace")

    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        conn.execute("BEGIN IMMEDIATE")
        try:
            claim = conn.execute(
                "SELECT * FROM claims WHERE id = ?", (args.claim,)
            ).fetchone()
            if claim is None:
                conn.execute("ROLLBACK")
                err = {"ok": False, "error": f"Claim #{args.claim} not found"}
                _emit(err, args.json, err["error"])
                return 1
            if claim["status"] != "active":
                conn.execute("ROLLBACK")
                err = {
                    "ok": False,
                    "error": f"Claim #{args.claim} is not active (status={claim['status']})",
                }
                _emit(err, args.json, err["error"])
                return 1

            conn.execute(
                """
                INSERT INTO attempts (address, agent, category, reason, best_code, created_at)
                VALUES (?, ?, ?, ?, ?, ?)
                """,
                (
                    claim["address"],
                    claim["agent"],
                    args.category,
                    args.reason,
                    best_code,
                    now_iso,
                ),
            )
            conn.execute(
                "UPDATE claims SET status = 'released', finished_at = ? WHERE id = ?",
                (now_iso, args.claim),
            )
            attempt_count = int(
                conn.execute(
                    "SELECT COUNT(*) FROM attempts WHERE address = ?",
                    (claim["address"],),
                ).fetchone()[0]
            )
            new_status = (
                "given_up" if (attempt_count >= 3 or args.force_giveup) else "open"
            )
            conn.execute(
                "UPDATE functions SET status = ? WHERE address = ?",
                (new_status, claim["address"]),
            )
            conn.execute("COMMIT")
        except BaseException:
            if conn.in_transaction:
                conn.execute("ROLLBACK")
            raise
    finally:
        conn.close()

    payload = {
        "ok": True,
        "claim_id": int(args.claim),
        "address": claim["address"],
        "attempts": attempt_count,
        "function_status": new_status,
    }
    _emit(
        payload,
        args.json,
        f"Released claim #{args.claim} {claim['address']} "
        f"(attempts={attempt_count}, status={new_status})",
    )
    return 0


def cmd_release_expired(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    now_iso = fmt_ts(now_utc())
    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        conn.execute("BEGIN IMMEDIATE")
        try:
            count = expire_stale_claims(conn, now_iso)
            conn.execute("COMMIT")
        except BaseException:
            if conn.in_transaction:
                conn.execute("ROLLBACK")
            raise
    finally:
        conn.close()

    payload = {"expired": count}
    _emit(payload, args.json, f"Expired {count} claim(s).")
    return 0


def _progress_bar(ratio: float, width: int = 30) -> str:
    clamped = max(0.0, min(1.0, ratio))
    filled = int(round(clamped * width))
    return "[" + ("#" * filled) + ("-" * (width - filled)) + "]"


def cmd_export_progress(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    conn = connect_db(db_path)
    try:
        ensure_schema(conn)
        st = compute_status(conn)
    finally:
        conn.close()

    fn_ratio = (st["matched"] / st["total"]) if st["total"] else 0.0
    byte_ratio = (st["matched_bytes"] / st["total_bytes"]) if st["total_bytes"] else 0.0
    lines = [
        "# Hexplore Decompilation Progress",
        "",
        f"Updated: {fmt_ts(now_utc())}",
        "",
        f"- **Matched under rules:** {st['matched']} / {st['total']} ({fn_ratio * 100:.2f}%)",
        f"- **Bytes matched:** {st['matched_bytes']} / {st['total_bytes']} ({byte_ratio * 100:.2f}%)",
        f"- **Open:** {st['open']} | **Claimed:** {st['claimed']} | **Given up:** {st['given_up']}",
        "",
        f"Functions: `{_progress_bar(fn_ratio)}` {fn_ratio * 100:.2f}%",
        f"Bytes:     `{_progress_bar(byte_ratio)}` {byte_ratio * 100:.2f}%",
        "",
        "## Per-Agent Breakdown",
        "",
        "| Agent | Matched | Matched Bytes | Active Claims |",
        "| --- | ---: | ---: | ---: |",
    ]
    if st["agents"]:
        for agent, info in st["agents"].items():
            lines.append(
                f"| {agent} | {info['matched']} | {info['matched_bytes']} | {info['active_claims']} |"
            )
    else:
        lines.append("| _(none yet)_ | 0 | 0 | 0 |")
    lines.extend(
        [
            "",
            "_Counts only. No original executable bytes or disassembly are stored here._",
            "",
        ]
    )

    out_path = resolve_path(root, args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {out_path}")
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--db",
        default=DEFAULT_DB,
        help=f"SQLite database path (default: {DEFAULT_DB}, relative to --root)",
    )
    parser.add_argument(
        "--root",
        default=str(REPO_ROOT),
        help="Repository root directory (default: repo root)",
    )
    sub = parser.add_subparsers(dest="command", required=True)

    p_init = sub.add_parser("init", help="Seed queue from function_index.json")
    p_init.add_argument("--index", default=DEFAULT_INDEX)
    p_init.add_argument("--include-thunks", action="store_true")

    p_status = sub.add_parser("status", help="Show queue status")
    p_status.add_argument("--json", action="store_true")

    p_claim = sub.add_parser("claim", help="Claim a function to decompile")
    p_claim.add_argument("--agent", required=True)
    p_claim.add_argument("--address", default=None)
    p_claim.add_argument("--max-size", type=int, default=None)
    p_claim.add_argument("--ttl-minutes", type=float, default=60.0)
    p_claim.add_argument("--json", action="store_true")

    p_submit = sub.add_parser("submit", help="Verify and submit a matched function")
    p_submit.add_argument("--claim", type=int, required=True)
    p_submit.add_argument("--source", required=True)
    p_submit.add_argument("--exe", default=None)
    p_submit.add_argument("--pack", default=None)
    p_submit.add_argument("--unit", default=None)
    p_submit.add_argument("--compiler", default="msvc4")
    p_submit.add_argument("--flags", default="/O2")
    p_submit.add_argument("--model", default="gemini-helium")
    p_submit.add_argument("--skip-verify-for-test", action="store_true")
    p_submit.add_argument("--json", action="store_true")

    p_giveup = sub.add_parser("giveup", help="Release a claim and log an attempt")
    p_giveup.add_argument("--claim", type=int, required=True)
    p_giveup.add_argument("--category", required=True)
    p_giveup.add_argument("--reason", required=True)
    p_giveup.add_argument("--best-code", default=None)
    p_giveup.add_argument("--force-giveup", action="store_true")
    p_giveup.add_argument("--json", action="store_true")

    p_expire = sub.add_parser("release-expired", help="Expire stale active claims")
    p_expire.add_argument("--json", action="store_true")

    p_export = sub.add_parser("export-progress", help="Write Markdown progress report")
    p_export.add_argument("--out", default=DEFAULT_PROGRESS)

    return parser


def main(argv: list[str] | None = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    root = Path(args.root).resolve()
    db_path = resolve_path(root, args.db)

    dispatch = {
        "init": cmd_init,
        "status": cmd_status,
        "claim": cmd_claim,
        "submit": cmd_submit,
        "giveup": cmd_giveup,
        "release-expired": cmd_release_expired,
        "export-progress": cmd_export_progress,
    }
    return dispatch[args.command](args, root, db_path)


if __name__ == "__main__":
    sys.exit(main())
