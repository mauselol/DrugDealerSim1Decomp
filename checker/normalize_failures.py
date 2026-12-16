#!/usr/bin/env python3
"""Normalise failures.csv categories to the canonical set, preserving the
original text in notes. Idempotent. Usage: normalize_failures.py [failures.csv]"""
import csv, sys
from collections import Counter
from pathlib import Path

CANON = ("mismatch", "blocked", "compile_error", "lint_refused", "unknown_signature")

def norm(cat):
    c = (cat or "").strip().lower()
    if c in CANON:
        return c
    if any(k in c for k in ("reloc", "mismatch", "disp32", "rel32", "/od", "codegen", "original compiled")):
        return "mismatch"
    if any(k in c for k in ("blocked", "oracle", "unmapped", "crash", "fault")):
        return "blocked"
    if "compile" in c:
        return "compile_error"
    if "lint" in c or "refus" in c:
        return "lint_refused"
    return "unknown_signature"

def main(argv):
    p = Path(argv[0]) if argv else Path(__file__).resolve().parent.parent / "tracker" / "failures.csv"
    rows = list(csv.DictReader(open(p, encoding="utf-8")))
    fields = list(rows[0].keys()) if rows else []
    changed = 0
    for r in rows:
        n = norm(r["category"])
        if n != r["category"]:
            orig = r["category"]
            r["category"] = n
            r["notes"] = (r["notes"] + " " if r["notes"] else "") + f"[orig-category: {orig}]"
            changed += 1
    # dedupe by (address, category, first_diff), keeping the earliest row
    seen, kept = set(), []
    for r in rows:
        key = (r["address"].lower(), r["category"], (r.get("first_diff") or "").strip())
        if key in seen:
            continue
        seen.add(key); kept.append(r)
    dropped = len(rows) - len(kept)
    with open(p, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=fields)
        w.writeheader(); w.writerows(kept)
    print(f"normalised {changed} of {len(rows)} rows, deduped {dropped} -> {p}")
    print(dict(Counter(r["category"] for r in kept)))
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
