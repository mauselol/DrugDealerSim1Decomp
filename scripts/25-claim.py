#!/usr/bin/env python3
"""
25-claim.py - claim functions from the open pool before solving them
(f4decomp-style: claim -> solve -> submit results.csv).

Storage: claims/claims.csv next to this repository (local coordination file;
not committed - your final submission is the results.csv pull request).
Claims expire automatically (default 4 hours) so a crashed agent cannot block
a function forever.

Usage:
  python scripts/25-claim.py claim 0x14081c650 [0x...] --agent roster-F [--ttl-min 240] [--note "..."]
  python scripts/25-claim.py release 0x14081c650 [0x...] --agent roster-F [--force]
  python scripts/25-claim.py list [--all]
  python scripts/25-claim.py expire

Exit codes: 0 ok, 2 refused (already claimed by another agent), 3 bad input.
"""
import argparse
import csv
import os
import sys
import time
from datetime import datetime, timedelta, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CLAIMS = ROOT / "claims"
CSV = CLAIMS / "claims.csv"
LOCK = CLAIMS / ".lock"
FIELDS = ["addr", "agent", "claimed_at", "expires_at", "note"]


def canon(s):
    s = (s or "").strip().lower()
    try:
        return f"0x{int(s, 16):x}"
    except ValueError:
        raise SystemExit(f"bad address: {s!r} (expected hex like 0x14081c650)")


def now():
    return datetime.now(timezone.utc)


def iso(dt):
    return dt.strftime("%Y-%m-%dT%H:%M:%SZ")


def parse(s):
    try:
        return datetime.strptime(s, "%Y-%m-%dT%H:%M:%SZ").replace(tzinfo=timezone.utc)
    except (TypeError, ValueError):
        return datetime(1970, 1, 1, tzinfo=timezone.utc)


def acquire(timeout=30):
    CLAIMS.mkdir(parents=True, exist_ok=True)
    deadline = time.time() + timeout
    while True:
        try:
            LOCK.mkdir()
            return
        except FileExistsError:
            if time.time() > deadline:
                raise SystemExit("claims lock timeout (another claim in progress?)")
            time.sleep(0.5)


def release_lock():
    try:
        LOCK.rmdir()
    except OSError:
        pass


def load():
    if not CSV.exists():
        return []
    with open(CSV, encoding="utf-8", newline="") as fh:
        return [r for r in csv.DictReader(fh) if r.get("addr")]


def save(rows):
    CLAIMS.mkdir(parents=True, exist_ok=True)
    with open(CSV, "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS)
        w.writeheader()
        for r in rows:
            w.writerow({k: r.get(k, "") for k in FIELDS})


def prune(rows):
    t = now()
    return [r for r in rows if parse(r.get("expires_at")) > t]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["claim", "release", "list", "expire"])
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--agent", required=False, default="")
    ap.add_argument("--ttl-min", type=int, default=240)
    ap.add_argument("--note", default="")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args(argv)

    if a.cmd == "list":
        for r in (load() if a.all else prune(load())):
            print(f"{r['addr']:<12} {r['agent']:<14} expires {r['expires_at']}  {r.get('note','')}")
        return 0

    acquire()
    try:
        rows = prune(load())
        if a.cmd == "expire":
            save(rows)
            print(f"active claims: {len(rows)}")
            return 0

        if not a.agent:
            print("--agent is required", file=sys.stderr)
            return 3
        if not a.addrs:
            print("give at least one address", file=sys.stderr)
            return 3
        addrs = [canon(x) for x in a.addrs]

        if a.cmd == "claim":
            by = {r["addr"]: r for r in rows}
            refused = []
            for addr in addrs:
                r = by.get(addr)
                if r and r["agent"].lower() != a.agent.lower():
                    refused.append((addr, r["agent"], r["expires_at"]))
            if refused:
                for addr, agent, exp in refused:
                    print(f"REFUSED {addr}: already claimed by {agent} until {exp}", file=sys.stderr)
                return 2
            exp = iso(now() + timedelta(minutes=a.ttl_min))
            for addr in addrs:
                rows = [r for r in rows if r["addr"] != addr]
                rows.append({"addr": addr, "agent": a.agent, "claimed_at": iso(now()),
                             "expires_at": exp, "note": a.note})
                print(f"claimed {addr} for {a.agent} until {exp}")
            save(rows)
            return 0

        if a.cmd == "release":
            keep, dropped = [], []
            for r in rows:
                if r["addr"] in addrs and (a.force or r["agent"].lower() == a.agent.lower()):
                    dropped.append(r["addr"])
                else:
                    keep.append(r)
            save(keep)
            print(f"released: {', '.join(dropped) if dropped else 'nothing'}")
            return 0
    finally:
        release_lock()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
