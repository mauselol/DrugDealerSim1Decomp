#!/usr/bin/env python3
"""Reorder results.csv notes so SEMANTIC evidence comes first, tools last.
Only touches rows where status=verified, byte_match!=yes and 'SEMANTIC' occurs
in notes but is not at the start. Idempotent.
Usage: 16-prefix-semantic.py
"""
import csv
from pathlib import Path

n_rows = 0
for p in [str(x) for x in Path(r"F:\dds-decomp\subagents").rglob("results*.csv")]:
    rows = list(csv.DictReader(open(p, encoding="utf-8-sig")))
    if not rows:
        continue
    fields = list(rows[0].keys())
    changed = 0
    for r in rows:
        notes = r.get("notes") or ""
        up = notes.upper()
        if ((r.get("status") or "").lower() == "verified"
                and (r.get("byte_match") or "").lower() != "yes"
                and "SEMANTIC" in up and not up.startswith("SEMANTIC")):
            idx = up.index("SEMANTIC")
            tools_part = notes[:idx].strip(" ;")
            sem_part = notes[idx:].strip()
            r["notes"] = (sem_part + (f" | {tools_part}" if tools_part else ""))
            changed += 1
    if changed:
        with open(p, "w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=fields)
            w.writeheader(); w.writerows(rows)
        n_rows += changed
        print(f"{p}: {changed} rows reordered")
print(f"total reordered: {n_rows}")
