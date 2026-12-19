#!/usr/bin/env python3
"""
model_compare.py - compare solver models across all subagent result files.
Reads C:\\dds-root\\dds-decomp\\subagents\\*\\results*.csv, groups by the `model` column:
  runs, verified, byte-exact, semantic, failed, attempted bytes, solved bytes,
  byte-match rate, solve rate.
Usage: python checker/model_compare.py [--md]   (--md prints a markdown table)
"""
import csv, glob, sys
from collections import defaultdict
from pathlib import Path

SUB = Path(r"C:\dds-root\dds-decomp\subagents")

def main(argv):
    md = "--md" in argv
    agg = defaultdict(lambda: {"runs": 0, "ver": 0, "byte": 0, "sem": 0, "fail": 0,
                               "attempt_b": 0, "solved_b": 0})
    for p in sorted(SUB.glob("*/results*.csv")):
        try:
            rows = list(csv.DictReader(open(p, encoding="utf-8")))
        except Exception:
            continue
        for r in rows:
            model = (r.get("model") or "unknown").strip() or "unknown"
            a = agg[model]
            a["runs"] += 1
            try: size = int(r.get("size") or 0)
            except ValueError: size = 0
            a["attempt_b"] += size
            st = (r.get("status") or "").strip().lower()
            bm = (r.get("byte_match") or "").strip().lower()
            if st in ("verified", "verified_semantic"):
                a["ver"] += 1; a["solved_b"] += size
                if bm == "yes": a["byte"] += 1
                else: a["sem"] += 1
            elif st == "failed":
                a["fail"] += 1
    rows = []
    for m, a in agg.items():
        solve_rate = 100.0 * a["ver"] / a["runs"] if a["runs"] else 0.0
        byte_rate = 100.0 * a["byte"] / a["ver"] if a["ver"] else 0.0
        rows.append((m, a, solve_rate, byte_rate))
    rows.sort(key=lambda x: (-x[1]["solved_b"], -x[1]["ver"]))
    hdr = ("model", "runs", "verified", "byte", "semantic", "failed", "solve %", "byte %", "solved bytes")
    if md:
        print("| " + " | ".join(hdr) + " |\n|" + "---|" * len(hdr))
        for m, a, sr, br in rows:
            print(f"| {m} | {a['runs']} | {a['ver']} | {a['byte']} | {a['sem']} | {a['fail']} | {sr:.1f} | {br:.1f} | {a['solved_b']:,} |")
    else:
        w = (44, 5, 9, 5, 9, 7, 8, 7, 12)
        print("".join(h.ljust(x) for h, x in zip(hdr, w)))
        for m, a, sr, br in rows:
            vals = (m, a["runs"], a["ver"], a["byte"], a["sem"], a["fail"], f"{sr:.1f}", f"{br:.1f}", f"{a['solved_b']:,}")
            print("".join(str(v).ljust(x) for v, x in zip(vals, w)))
    if not rows:
        print("no solver results yet")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
