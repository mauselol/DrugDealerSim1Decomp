#!/usr/bin/env python3
"""
task.py - Smart function picker with history for DDS1 decompilation.
Like Spore's task.py: lists functions sorted by fewest attempts, then size.
Shows full context + attempt history for a specific address.

Usage:
    python scripts/task.py --list --max-size 128 --json
    python scripts/task.py --list --json
    python scripts/task.py 0x140239520 --json
    python scripts/task.py --by diff --max-size 256 --json
"""
import argparse
import csv
import json
import sys
import os
from pathlib import Path
from typing import Dict, List, Optional, Any

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
TRACKER_CSV = ROOT / "tracker" / "functions.csv"
PACKS_DIR = ROOT / "packs"
MAIN_DIR = PACKS_DIR / "main"
DDS_ROOT = Path(os.environ.get("DDS_ROOT", r"C:\dds-root\dds-decomp"))
CANDIDATES_CSV = DDS_ROOT / "inventory" / "candidates-open.csv"

# Status order for sorting (unidentified first)
STATUS_ORDER = {
    "unidentified": 0,
    "identified": 1,
    "decompiled": 2,
    "reconstructed": 3,
    "verified": 4,
    "verified_semantic": 4,
}

VERIFIED_STATUSES = ("verified", "verified_semantic")


def load_tracker() -> List[Dict]:
    """Load tracker/functions.csv as list of dicts."""
    if not TRACKER_CSV.exists():
        return []
    with open(TRACKER_CSV, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        return list(reader)


def load_open_pool(tracker_rows: List[Dict]) -> List[Dict]:
    """Load the open pool (candidates-open.csv) minus already-verified addresses.

    Falls back to unverified tracker rows when the pool file is absent.
    """
    verified = {r.get("address", "").lower() for r in tracker_rows
                if r.get("status", "") in VERIFIED_STATUSES}
    by_addr = {r.get("address", "").lower(): r for r in tracker_rows}

    pool = []
    seen = set()
    if CANDIDATES_CSV.exists():
        with open(CANDIDATES_CSV, newline="", encoding="utf-8") as f:
            reader = csv.DictReader(f, fieldnames=["address", "size", "name"])
            for row in reader:
                addr = (row.get("address") or "").strip().lower()
                if not addr or addr in verified or addr in seen:
                    continue
                seen.add(addr)
                tr = by_addr.get(addr, {})
                pool.append({
                    "address": addr,
                    "size": row.get("size") or tr.get("size", "0"),
                    "name": row.get("name") or tr.get("name", ""),
                    "class": tr.get("class", ""),
                    "provenance": tr.get("provenance", "ghidra"),
                    "status": tr.get("status", "unidentified"),
                })
    else:
        for row in tracker_rows:
            addr = row.get("address", "").lower()
            if addr and addr not in verified:
                pool.append(row)
    return pool



def load_tracker() -> List[Dict]:
    """Load tracker/functions.csv as list of dicts."""
    if not TRACKER_CSV.exists():
        return []
    with open(TRACKER_CSV, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        return list(reader)


def get_attempt_count(addr: str, tracker_rows: List[Dict]) -> int:
    """Count how many result rows exist for this address (from tracker attempts column)."""
    # The tracker has an 'attempts' column
    for row in tracker_rows:
        if row.get("address", "").lower() == addr.lower():
            try:
                return int(row.get("attempts", 0))
            except ValueError:
                return 0
    return 0


def get_pack_path(addr: str) -> Optional[Path]:
    """Find pack directory for address in packs/main."""
    addr_norm = addr.lower().replace("0x", "")
    main_pack = MAIN_DIR / f"0x{addr_norm}"
    if main_pack.exists():
        return main_pack
    return None


def load_best_attempt(pack_dir: Path) -> Optional[Dict]:
    """Load the best (lowest diff_bytes) attempt from best_attempts.json."""
    f = pack_dir / "best_attempts.json"
    if not f.exists():
        return None
    try:
        attempts = json.loads(f.read_text(encoding="utf-8"))
        if not attempts:
            return None
        # Return the one with lowest diff_bytes
        best = min(attempts, key=lambda x: x.get("diff_bytes", 999999))
        return best
    except Exception:
        return None


def load_pack_json(pack_dir: Path) -> Optional[Dict]:
    """Load pack.json metadata."""
    f = pack_dir / "pack.json"
    if not f.exists():
        return None
    try:
        return json.loads(f.read_text(encoding="utf-8"))
    except Exception:
        return None


def list_functions(
    tracker_rows: List[Dict],
    max_size: Optional[int] = None,
    by: str = "attempts",  # "attempts", "diff", "size"
    min_size: Optional[int] = None,
    status_filter: Optional[str] = None,
) -> List[Dict]:
    """Return list of function dicts sorted by the specified criteria."""
    functions = []

    for row in tracker_rows:
        addr = row.get("address", "")
        if not addr:
            continue

        # Filter by status
        if status_filter and row.get("status", "") != status_filter:
            continue

        # Parse size
        try:
            size = int(row.get("size", 0))
        except ValueError:
            size = 0

        if min_size and size < min_size:
            continue
        if max_size and size > max_size:
            continue

        # Get pack info
        pack_dir = get_pack_path(addr)

        # Get attempt count from tracker
        attempts = get_attempt_count(addr, tracker_rows)

        # Get pack info
        pack_json = load_pack_json(pack_dir) if pack_dir else {}
        best_attempt = load_best_attempt(pack_dir) if pack_dir else None

        # Get last note from best_attempts
        last_note = ""
        if best_attempt:
            last_note = best_attempt.get("note", "")

        # Determine class
        cls = row.get("class", "") or pack_json.get("class", "")

        # Determine status
        status = row.get("status", "unidentified")

        functions.append({
            "addr": addr,
            "size": size,
            "attempts": attempts,
            "status": status,
            "class": cls,
            "name": row.get("name", ""),
            "provenance": row.get("provenance", ""),
            "pack": str(pack_dir) if pack_dir else "",
            "last_note": last_note,
            "best_diff_bytes": best_attempt.get("diff_bytes") if best_attempt else None,
            "best_status": best_attempt.get("status") if best_attempt else None,
            "flags": pack_json.get("flags", []),
            "accept_also": pack_json.get("accept_also", []),
            "signature": pack_json.get("signature", ""),
            "provenance_pack": pack_json.get("provenance", ""),
        })

    # Sort
    if by == "attempts":
        # Fewest attempts first, then smallest size
        functions.sort(key=lambda f: (f["attempts"], f["size"]))
    elif by == "diff":
        # Fewest differing bytes first (from best_attempt), then size
        functions.sort(key=lambda f: (f["best_diff_bytes"] or 999999, f["size"]))
    elif by == "size":
        # Smallest first
        functions.sort(key=lambda f: f["size"])
    else:
        # Default: attempts then size
        functions.sort(key=lambda f: (f["attempts"], f["size"]))

    return functions


def get_function_context(addr: str, tracker_rows: List[Dict]) -> Optional[Dict]:
    """Get full context + history for a specific address."""
    addr_norm = addr.lower().replace("0x", "")
    full_addr = f"0x{addr_norm}"

    # Find in tracker
    tracker_row = None
    for row in tracker_rows:
        if row.get("address", "").lower() == full_addr.lower():
            tracker_row = row
            break

    if not tracker_row:
        return None

    pack_dir = get_pack_path(full_addr)
    pack_json = load_pack_json(pack_dir) if pack_dir else {}
    best_attempt = load_best_attempt(pack_dir) if pack_dir else None

    # Load all attempts for history
    history = []
    if pack_dir:
        f = pack_dir / "best_attempts.json"
        if f.exists():
            try:
                attempts = json.loads(f.read_text(encoding="utf-8"))
                for a in attempts:
                    history.append({
                        "diff_bytes": a.get("diff_bytes"),
                        "note": a.get("note", ""),
                        "status": a.get("status", ""),
                        "code_preview": a.get("code", "")[:200] + "..." if len(a.get("code", "")) > 200 else a.get("code", "")
                    })
            except Exception:
                pass

    # Get source file if exists
    source_file = ""
    if pack_dir:
        starter = pack_dir / "starter.cpp"
        if starter.exists():
            source_file = str(starter)

    # Get closed PR references (would need GitHub API - placeholder)
    closed_prs = []

    return {
        "address": full_addr,
        "size": int(tracker_row.get("size", 0)),
        "status": tracker_row.get("status", "unidentified"),
        "byte_match": tracker_row.get("byte_match", ""),
        "semantic_test": tracker_row.get("semantic_test", ""),
        "class": tracker_row.get("class", "") or pack_json.get("class", ""),
        "name": tracker_row.get("name", ""),
        "provenance": tracker_row.get("provenance", "") or pack_json.get("provenance", ""),
        "flags": pack_json.get("flags", []),
        "accept_also": pack_json.get("accept_also", []),
        "signature": pack_json.get("signature", ""),
        "pack": str(pack_dir) if pack_dir else "",
        "attempts": get_attempt_count(full_addr, tracker_rows),
        "history": history,
        "best_attempt": {
            "code": best_attempt.get("code", "") if best_attempt else "",
            "diff_bytes": best_attempt.get("diff_bytes") if best_attempt else None,
            "note": best_attempt.get("note", "") if best_attempt else "",
            "status": best_attempt.get("status", "") if best_attempt else "",
        } if best_attempt else None,
        "source_file": source_file,
        "closed_prs": closed_prs,
        "callees": pack_json.get("callees", {}),
        "globals": pack_json.get("globals", {}),
        "class_layout": pack_json.get("class_layout", {}),
        "standards_checklist": pack_json.get("standards_checklist", []),
        "kit_version": pack_json.get("kit_version", "unknown"),
    }


def main():
    ap = argparse.ArgumentParser(description="Smart function picker with history for DDS1 decompilation")
    ap.add_argument("address", nargs="?", help="Function address (e.g., 0x140239520) to get full context")
    ap.add_argument("--list", action="store_true", help="List available functions")
    ap.add_argument("--max-size", type=int, help="Maximum function size (bytes)")
    ap.add_argument("--min-size", type=int, help="Minimum function size (bytes)")
    ap.add_argument("--by", choices=["attempts", "diff", "size"], default="attempts",
                    help="Sort by: attempts (fewest first), diff (fewest differing bytes), size (smallest)")
    ap.add_argument("--status", help="Filter by status (unidentified, identified, decompiled, reconstructed, verified)")
    ap.add_argument("--count", type=int, default=50, help="Maximum number of functions to show in list")
    ap.add_argument("--json", action="store_true", help="Output JSON")

    args = ap.parse_args()

    tracker_rows = load_tracker()

    if args.address:
        # Single function context
        ctx = get_function_context(args.address, tracker_rows)
        if not ctx:
            result = {"error": f"Function {args.address} not found in tracker"}
            print(json.dumps(result) if args.json else result["error"])
            return 1
        if args.json:
            print(json.dumps(ctx, indent=2))
        else:
            # Human-readable output
            print(f"=== {ctx['address']} ===")
            print(f"Status: {ctx['status']} (byte_match={ctx['byte_match']})")
            print(f"Size: {ctx['size']} bytes")
            print(f"Class: {ctx['class']}")
            print(f"Name: {ctx['name']}")
            print(f"Provenance: {ctx['provenance']}")
            print(f"Attempts: {ctx['attempts']}")
            print(f"Pack: {ctx['pack']}")
            print(f"Flags: {ctx['flags']}")
            print(f"Accept also: {ctx['accept_also']}")
            print(f"Signature: {ctx['signature']}")
            print(f"Callees: {len(ctx['callees'])}")
            print(f"Globals: {len(ctx['globals'])}")
            print(f"Class layout: {list(ctx['class_layout'].keys())}")
            print(f"Standards checklist: {ctx['standards_checklist']}")
            print(f"Kit version: {ctx['kit_version']}")
            print()
            if ctx['best_attempt']:
                ba = ctx['best_attempt']
                print(f"--- Best Attempt (diff={ba['diff_bytes']}, status={ba['status']}) ---")
                print(f"Note: {ba['note']}")
                print(ba['code'][:500])
            if ctx['history']:
                print()
                print("--- Attempt History ---")
                for i, h in enumerate(ctx['history']):
                    print(f"  {i+1}. diff={h['diff_bytes']} status={h['status']} note={h['note']}")
        return 0

    if args.list or not args.address:
        # List functions from the open pool (verified addresses excluded)
        pool = load_open_pool(tracker_rows)
        funcs = list_functions(
            pool,
            max_size=args.max_size,
            min_size=args.min_size,
            by=args.by,
            status_filter=args.status,
        )

        # Limit count
        funcs = funcs[:args.count]

        if args.json:
            print(json.dumps({"functions": funcs}, indent=2))
        else:
            print(f"{'Address':<14} {'Size':>6} {'Attempts':>8} {'Status':<14} {'Class':<12} {'Name':<30} {'Last Note'}")
            print("-" * 120)
            for f in funcs:
                note = f['last_note'][:50] if f['last_note'] else ""
                print(f"{f['addr']:<14} {f['size']:>6} {f['attempts']:>8} {f['status']:<14} {f['class']:<12} {f['name']:<30} {note}")
        return 0

    # No address and no --list: show help
    ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main())