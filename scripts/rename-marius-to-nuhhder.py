#!/usr/bin/env python3
"""Rename solver field value Marius -> Nuhhder in subagent results CSVs.
Only the solver field is changed. Paths are not touched."""
import csv
import glob
import sys
from pathlib import Path

OLD = "Marius"
NEW = "Nuhhder"
total = 0
for p in sorted(glob.glob(r"F:\dds-decomp\subagents\*\results*.csv")):
    path = Path(p)
    with open(path, encoding="utf-8-sig", newline="") as fh:
        reader = csv.DictReader(fh)
        fields = reader.fieldnames
        if not fields or "solver" not in fields:
            continue
        rows = list(reader)
    n = 0
    for r in rows:
        if (r.get("solver") or "").strip() == OLD:
            r["solver"] = NEW
            n += 1
    if n:
        with open(path, "w", encoding="utf-8", newline="") as fh:
            w = csv.DictWriter(fh, fieldnames=fields)
            w.writeheader()
            for r in rows:
                w.writerow({k: r.get(k, "") for k in fields})
        total += n
        print(f"{p}: {n} rows")
print(f"renamed {total} solver fields {OLD} -> {NEW}")
