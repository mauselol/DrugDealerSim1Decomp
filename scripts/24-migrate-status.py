#!/usr/bin/env python3
"""One-shot migration: rows with status=verified but byte_match!=yes become
status=verified_semantic (semantic-only tier). Idempotent.
Usage: 24-migrate-status.py
"""
import csv
from pathlib import Path

p = Path(__file__).resolve().parent.parent / "tracker" / "functions.csv"
rows = list(csv.DictReader(open(p, encoding="utf-8-sig")))
fields = list(rows[0].keys())
n = 0
for r in rows:
    if r["status"] == "verified" and (r.get("byte_match") or "").lower() != "yes":
        r["status"] = "verified_semantic"
        n += 1
with open(p, "w", newline="", encoding="utf-8") as fh:
    w = csv.DictWriter(fh, fieldnames=fields)
    w.writeheader(); w.writerows(rows)
print(f"migrated {n} rows verified -> verified_semantic ({p})")
