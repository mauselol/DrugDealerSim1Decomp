#!/usr/bin/env python3
"""Rename the credited solver name in tracker + subagent result CSVs.
Only the `solver` FIELD VALUE is renamed (not filesystem paths). Idempotent.
Usage: 15-rename-solver.py [old] [new]
"""
import csv, glob, sys
from pathlib import Path

OLD = sys.argv[1] if len(sys.argv) > 1 else "owner"
NEW = sys.argv[2] if len(sys.argv) > 2 else "contributor"
ROOT = Path(__file__).resolve().parent.parent
files = [ROOT / "tracker" / "functions.csv"]
files += [Path(p) for p in glob.glob(r"C:\dds-root\dds-decomp\subagents\*\results*.csv")]
total = 0
for p in files:
    if not p.exists():
        continue
    rows = list(csv.DictReader(open(p, encoding="utf-8-sig")))
    if not rows or "solver" not in rows[0]:
        continue
    fields = list(rows[0].keys())
    n = 0
    for r in rows:
        if (r.get("solver") or "").strip() == OLD:
            r["solver"] = NEW
            n += 1
    if n:
        with open(p, "w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=fields)
            w.writeheader(); w.writerows(rows)
        total += n
        print(f"{p}: {n} rows")
print(f"renamed {total} solver fields {OLD} -> {NEW}")
