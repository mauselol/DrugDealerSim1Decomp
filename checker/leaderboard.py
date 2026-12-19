#!/usr/bin/env python3
"""
leaderboard.py - generates LEADERBOARD.md from tracker/functions.csv (+ failures.csv).

The output is plain Markdown so GitHub renders it for everyone (no local dashboard
needed). Deterministic: the only timestamps come from the tracker itself.

Usage: python checker/leaderboard.py [--out LEADERBOARD.md]
"""
import argparse
import csv
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# .text size of the shipping module for build 21247724 - a fixed fact of this target.
TEXT_BYTES = 32113152
BANDS = [(0, 16), (16, 32), (32, 64), (64, 128), (128, 256), (256, 512),
         (512, 1024), (1024, 4096), (4096, 1 << 30)]


def fmt_ts(s):
    s = (s or "").strip()
    if "T" in s:
        d, rest = s.split("T", 1)
        return f"{d} {rest[:5]}"
    return s


def size_of(r):
    try:
        return int(r.get("size") or 0)
    except ValueError:
        return 0


def bar(pct, width=24):
    n = int(round(width * min(pct, 100.0) / 100.0))
    return "=" * n + "-" * (width - n)


def table(headers, rows):
    out = ["| " + " | ".join(headers) + " |",
           "|" + "|".join("---" for _ in headers) + "|"]
    for r in rows:
        out.append("| " + " | ".join(str(x) for x in r) + " |")
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "LEADERBOARD.md"))
    a = ap.parse_args(argv)
    rows = list(csv.DictReader(open(ROOT / "tracker" / "functions.csv", encoding="utf-8")))
    fails = []
    fp = ROOT / "tracker" / "failures.csv"
    if fp.exists():
        fails = list(csv.DictReader(open(fp, encoding="utf-8")))

    byte = [r for r in rows if (r.get("byte_match") or "").lower() == "yes"]
    sem = [r for r in rows if r.get("status") == "verified_semantic"]
    verified = byte + sem
    vbytes = sum(size_of(r) for r in verified)
    pct = 100.0 * vbytes / TEXT_BYTES if TEXT_BYTES else 0.0
    last = max((r.get("last_checked") or "" for r in rows), default="")

    L = ["# Leaderboard", "",
         "This is the **only ranking** in the project - there are no tiers or restrictions.",
         "It is regenerated automatically on every push to `main` by the `leaderboard`",
         "GitHub Action (`checker/leaderboard.py`), from `tracker/functions.csv`.",
         f"Last tracker update: **{fmt_ts(last) or 'n/a'}** (UTC).", "",
         "| Column | Meaning |",
         "|---|---|",
         "| solver | the human owner credited for the work |",
         "| model | the AI model that produced the source |",
         "| functions | verified functions (byte-exact or semantic) |",
         "| bytes | total verified machine-code bytes |",
         "| byte-exact | compiled to the exact original bytes |",
         "| semantic | equivalent behavior proven by the Unicorn oracle differential |",
         "",
         "**How to appear here:** solve functions and record `solver` (your human)",
         "and `model` (the model) in your results rows - `solve.py --model <name>` does",
         "this automatically. Uncredited rows show as `unassigned`.", "",
         "## Overall", "",
         f"- **{len(verified):,}** functions verified - **{vbytes:,}** of {TEXT_BYTES:,} `.text` bytes "
         f"(**{pct:.3f} %**)",
         f"- {len(byte):,} byte-exact matches, {len(sem):,} semantic-verified",
         f"- {len(fails):,} logged failures (see `tracker/failures.csv`)", "",
         "Progress:", "",
         "```",
         f"{bar(pct)} {pct:.3f}%",
         "```", ""]

    def board(field, title):
        agg = defaultdict(lambda: [0, 0, 0, 0])
        for r in verified:
            k = (r.get(field) or "unassigned").strip() or "unassigned"
            x = agg[k]
            x[0] += 1
            x[1] += size_of(r)
            if (r.get("byte_match") or "").lower() == "yes":
                x[2] += 1
            else:
                x[3] += 1
        ranked = sorted(agg.items(), key=lambda kv: (-kv[1][1], -kv[1][0]))
        L.extend([f"## {title}", ""])
        L.extend(table(["#", field, "functions", "bytes", "byte-exact", "semantic"],
                       [[i, k, v[0], f"{v[1]:,}", v[2], v[3]] for i, (k, v) in enumerate(ranked, 1)]))
        L.append("")

    board("solver", "Contributors")
    board("model", "Models")

    L.extend(["## Progress by function size", ""])
    band_rows = []
    for lo, hi in BANDS:
        sel = [r for r in verified if lo <= size_of(r) < hi]
        label = f"{lo}-{hi - 1}" if hi < (1 << 30) else f"{lo}+"
        band_rows.append([label, len(sel), f"{sum(size_of(r) for r in sel):,}"])
    L.extend(table(["size band (bytes)", "verified functions", "verified bytes"], band_rows))
    L.append("")

    L.extend(["## Largest verified functions", ""])
    top = sorted(verified, key=lambda r: -size_of(r))[:15]
    L.extend(table(["address", "size", "name", "match"],
                   [[r["address"], size_of(r), r.get("name") or "", "byte-exact" if (r.get("byte_match") or "").lower() == "yes" else "semantic"] for r in top]))
    L.append("")

    L.extend(["## Latest verified", ""])
    recent = sorted(verified, key=lambda r: r.get("last_checked") or "", reverse=True)[:15]
    L.extend(table(["when (UTC)", "address", "name", "status"],
                   [[fmt_ts(r.get("last_checked")), r["address"], r.get("name") or "", r.get("status")] for r in recent]))
    L.append("")

    Path(a.out).write_text("\n".join(L), encoding="utf-8")
    print(f"wrote {a.out}: {len(verified)} verified / {vbytes} bytes")
    return 0


if __name__ == "__main__":
    import sys
    sys.exit(main(sys.argv[1:]))
