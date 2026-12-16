#!/usr/bin/env python3
"""
tracker.py - function match/fail tracking for the DDS1 decompilation.
Adapted from f4decomp's model: one record per function (address, name,
provenance, unit, flags), every failed attempt logged (giveup-style:
category / still differs / suspected cause), status ladder with a hard
gate: VERIFIED requires evidence (semantic_test text or byte_match=yes).

Usage (run from tracker dir or pass --dir):
  tracker.py init [dir]
  tracker.py add <addr> <name> <provenance> [--class C] [--unit U]
  tracker.py set <addr> status=<s> [--semantic "..."] [--byte-match yes|no]
                     [--second-build "..."] [--flags "..."] [--notes "..."]
  tracker.py fail <addr> <category> [--cause "..."] [--diff "..."] [--notes "..."]
  tracker.py stats
  tracker.py list [--status S] [--class C] [--search text]
Default dir: <repo>/tracker (functions.csv + failures.csv).
Categories: compile_error | mismatch | semantic_fail | lint_refused |
            missing_header | unknown_signature | blocked
"""
import csv, sys
from datetime import datetime, timezone
from pathlib import Path

STANDARDS_VERSION = "DDS-2026-12-14.1"
FUNC_FIELDS = ["address", "name", "provenance", "class", "unit", "flags", "size",
               "status", "byte_match", "semantic_test", "second_build",
               "standards_version", "attempts", "last_checked", "solver", "model",
               "notes"]
FAIL_FIELDS = ["date_utc", "address", "name", "attempt", "result", "category",
               "first_diff", "suspected_cause", "notes"]
STATUSES = ["unidentified", "identified", "decompiled", "reconstructed", "verified_semantic", "verified"]
CATEGORIES = ["compile_error", "mismatch", "semantic_fail", "lint_refused",
              "missing_header", "unknown_signature", "blocked"]

def paths(d):
    d = Path(d)
    return d / "functions.csv", d / "failures.csv"

def load_funcs(d):
    f, _ = paths(d)
    if not f.exists(): return []
    return list(csv.DictReader(open(f, newline="", encoding="utf-8")))

def save_funcs(d, rows):
    f, _ = paths(d)
    with open(f, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=FUNC_FIELDS); w.writeheader()
        for r in rows: w.writerow({k: r.get(k, "") for k in FUNC_FIELDS})

def canon_addr(s):
    """One canonical address form: lowercase 0x-hex without leading zeros."""
    s = (s or "").strip().lower()
    if not s:
        return ""
    return f"0x{int(s, 16):x}"

def find(rows, addr):
    addr = canon_addr(addr)
    for r in rows:
        if canon_addr(r["address"]) == addr: return r
    return None

def now(): return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")

def opt(argv, flag, default=""):
    return argv[argv.index(flag) + 1] if flag in argv else default

def cmd_init(d):
    f, fl = paths(d); Path(d).mkdir(parents=True, exist_ok=True)
    if not f.exists(): save_funcs(d, [])
    if not fl.exists():
        with open(fl, "w", newline="", encoding="utf-8") as fh:
            csv.DictWriter(fh, fieldnames=FAIL_FIELDS).writeheader()
    print(f"tracker initialised in {d}"); return 0

def cmd_add(d, argv):
    if len(argv) < 3: print("usage: add <addr> <name> <provenance> [--class C] [--unit U]"); return 2
    addr, name, prov = canon_addr(argv[0]), argv[1], argv[2]
    rows = load_funcs(d)
    for r in rows:
        if r["name"] == name and canon_addr(r["address"]) != addr:
            print(f"REFUSED Q6: name {name} already bound to {r['address']}"); return 1
    if find(rows, addr):
        print(f"already tracked: {addr}"); return 0
    rows.append({"address": addr, "name": name, "provenance": prov,
                 "class": opt(argv, "--class"), "unit": opt(argv, "--unit"), "flags": "",
                 "size": opt(argv, "--size"), "solver": opt(argv, "--solver"),
                 "model": opt(argv, "--model"),
                 "status": "identified", "byte_match": "", "semantic_test": "",
                 "second_build": "", "standards_version": STANDARDS_VERSION,
                 "attempts": "0", "last_checked": now(), "notes": ""})
    save_funcs(d, rows); print(f"tracked {addr} {name} ({prov})"); return 0

def cmd_set(d, argv):
    if len(argv) < 2 or not argv[1].startswith("status="):
        print("usage: set <addr> status=<s> [--semantic ..] [--byte-match ..] [--second-build ..] [--flags ..] [--notes ..]"); return 2
    rows = load_funcs(d); r = find(rows, argv[0])
    if not r: print(f"not tracked: {argv[0]} (add it first)"); return 1
    status = argv[1].split("=", 1)[1]
    if status not in STATUSES: print(f"bad status {status}; choose {STATUSES}"); return 2
    # H4: build a PROSPECTIVE row, gate it, and only then commit.
    prop = dict(r)
    if opt(argv, "--semantic"): prop["semantic_test"] = opt(argv, "--semantic")
    if opt(argv, "--byte-match"): prop["byte_match"] = opt(argv, "--byte-match")
    if opt(argv, "--second-build"): prop["second_build"] = opt(argv, "--second-build")
    if opt(argv, "--flags"): prop["flags"] = opt(argv, "--flags")
    if opt(argv, "--size"): prop["size"] = opt(argv, "--size")
    if opt(argv, "--solver"): prop["solver"] = opt(argv, "--solver")
    if opt(argv, "--model"): prop["model"] = opt(argv, "--model")
    if opt(argv, "--notes"): prop["notes"] = opt(argv, "--notes")
    prop["status"] = status
    if status in ("verified", "verified_semantic"):
        ev = (prop.get("semantic_test") or "").strip()
        ok_bm = (prop.get("byte_match") or "").lower() == "yes"
        if status == "verified" and not ok_bm:
            print("REFUSED Q7/gate: verified now means byte-proven - use verified_semantic for SEMANTIC evidence")
            return 1
        if status == "verified_semantic" and not ev.upper().startswith("SEMANTIC"):
            print("REFUSED Q7/gate: verified_semantic requires SEMANTIC evidence")
            return 1
    r.update(prop); r["last_checked"] = now()
    save_funcs(d, rows); print(f"{r['address']} {r['name']}: status={status}"); return 0

def cmd_fail(d, argv):
    if len(argv) < 2: print("usage: fail <addr> <category> [--cause ..] [--diff ..] [--notes ..]"); return 2
    addr, cat = argv[0], argv[1]
    if cat not in CATEGORIES: print(f"bad category {cat}; choose {CATEGORIES}"); return 2
    rows = load_funcs(d); r = find(rows, addr)
    if not r: print(f"not tracked: {addr} (add it first)"); return 1
    r["attempts"] = str(int(r.get("attempts") or 0) + 1)
    r["last_checked"] = now(); save_funcs(d, rows)
    _, fl = paths(d)
    with open(fl, "a", newline="", encoding="utf-8") as fh:
        csv.DictWriter(fh, fieldnames=FAIL_FIELDS).writerow({
            "date_utc": now(), "address": addr, "name": r["name"], "attempt": r["attempts"],
            "result": "fail", "category": cat, "first_diff": opt(argv, "--diff"),
            "suspected_cause": opt(argv, "--cause"), "notes": opt(argv, "--notes")})
    print(f"logged failure #{r['attempts']} for {r['name']} [{cat}] - status stays {r['status']}")
    return 0

def cmd_stats(d):
    rows = load_funcs(d); _, fl = paths(d)
    fails = list(csv.DictReader(open(fl, encoding="utf-8"))) if fl.exists() else []
    counts = {s: 0 for s in STATUSES}
    for r in rows: counts[r["status"]] = counts.get(r["status"], 0) + 1
    total = len(rows); verified = counts.get("verified", 0)
    debt = [r for r in rows if r["name"].startswith("FUN_") and r["status"] != "verified"]
    from collections import Counter
    fc = Counter(x["category"] for x in fails)
    print("=== DDS1 FUNCTION TRACKER ===")
    print(f"total tracked      : {total}")
    for s in STATUSES: print(f"  {s:<15}: {counts.get(s,0)}")
    if total: print(f"verified           : {verified} ({100*verified/total:.1f}%)")
    bm = sum(1 for r in rows if r["byte_match"].lower() == "yes")
    print(f"byte-matched (bonus): {bm}")
    print(f"FUN_ placeholder debt: {len(debt)}")
    print(f"total attempts logged: {sum(int(r.get('attempts') or 0) for r in rows)}  (failures.csv rows: {len(fails)})")
    if fc: print("failures by category:", dict(fc.most_common()))
    recent = fails[-5:]
    if recent:
        print("recent failures:")
        for x in reversed(recent):
            print(f"  {x['date_utc']} {x['address']} {x['name']} [{x['category']}] cause: {x['suspected_cause'] or '-'}")
    return 0

def cmd_list(d, argv):
    rows = load_funcs(d)
    st, kl, q = opt(argv, "--status"), opt(argv, "--class"), opt(argv, "--search")
    for r in rows:
        if st and r["status"] != st: continue
        if kl and r["class"] != kl: continue
        if q and q.lower() not in (r["name"] + r["address"]).lower(): continue
        print(f"{r['address']:<14} {r['status']:<14} attempts={r['attempts']:<3} {r['name']}  [{r['class']}]")
    return 0

def main(argv):
    # tracker dir: --dir X anywhere, else <repo>/tracker
    if "--dir" in argv:
        i = argv.index("--dir"); d = argv[i + 1]; del argv[i:i + 2]
    else:
        d = str(Path(__file__).resolve().parent.parent / "tracker")
    if not argv: print(__doc__); return 2
    cmd, rest = argv[0], argv[1:]
    if cmd == "init": return cmd_init(d)
    if cmd == "add": return cmd_add(d, rest)
    if cmd == "set": return cmd_set(d, rest)
    if cmd == "fail": return cmd_fail(d, rest)
    if cmd == "stats": return cmd_stats(d)
    if cmd == "list": return cmd_list(d, rest)
    print(f"unknown command: {cmd}"); return 2

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
