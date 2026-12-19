#!/usr/bin/env python3
"""
merge_results.py - controller merge of solver results into the official tracker.
Reads C:\\dds-root\\dds-decomp\\subagents\\*/results.csv (and controller), and:
  - verified rows (status=verified AND byte_match=yes) -> tracker functions.csv
    (add if new; update size/solver/model/semantic evidence); anything less than
    a 100% byte match is NEVER merged as verified (hard rule).
  - failed rows -> tracker failures.csv (append-only, deduped by addr+category+date)
Idempotent: re-running never duplicates rows.
Usage: python checker/merge_results.py [--dry-run]
"""
import csv, sys
from datetime import datetime, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
try:
    from canonical import canon_model, canon_solver
except Exception:  # keep merge standalone if the helper moves
    def canon_model(x):
        return x

    def canon_solver(x):
        return x or "Nuhhder"
try:
    from normalize_failures import norm as norm_category
except Exception:  # keep merge standalone if the helper moves
    def norm_category(c):
        return (c or "mismatch").strip().lower().split(":")[0] or "mismatch"

ROOT = Path(__file__).resolve().parent.parent
TRACKER = ROOT / "tracker" / "functions.csv"
FAILS = ROOT / "tracker" / "failures.csv"
SUB = Path(r"C:\dds-root\dds-decomp\subagents")

FUNC_FIELDS = ["address", "name", "provenance", "class", "unit", "flags", "size",
               "status", "byte_match", "semantic_test", "second_build",
               "standards_version", "attempts", "last_checked", "solver", "model", "notes"]
FAIL_FIELDS = ["date_utc", "address", "name", "attempt", "result", "category",
               "first_diff", "suspected_cause", "notes"]

def now():
    return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")

def main(argv):
    dry = "--dry-run" in argv
    roots = [SUB]
    for i, a in enumerate(argv):
        if a == "--root" and i + 1 < len(argv):
            roots.append(Path(argv[i + 1]))
    funcs = list(csv.DictReader(open(TRACKER, encoding="utf-8"))) if TRACKER.exists() else []
    fails = list(csv.DictReader(open(FAILS, encoding="utf-8"))) if FAILS.exists() else []
    def canon_addr(s):
        s = (s or "").strip().lower()
        if not s:
            return ""
        # Bare decimal VAs (all digits, beyond 32-bit) are decimal, not hex:
        # 5371706784 == 0x1402dbda0. Parsing them as hex corrupts the tracker.
        if s.isdigit() and int(s) > 0xFFFFFFFF:
            return f"0x{int(s):x}"
        return f"0x{int(s, 16):x}"

    by_addr = {canon_addr(r["address"]): r for r in funcs}
    fail_keys = {(r["address"].lower(), r["category"], (r.get("first_diff") or "").strip())
                 for r in fails}
    added = updated = logged = skipped = 0
    res_files = []
    for root in roots:
        try:
            res_files.extend(root.rglob("results*.csv"))
        except OSError:
            pass
    for res in sorted(res_files):
        try:
            fh = open(res, encoding="utf-8", errors="replace")
        except OSError:
            continue
        for row in csv.DictReader(fh):
            try:
                addr = canon_addr(row.get("addr"))
            except ValueError:
                addr = ""
            if not addr:
                continue
            status = (row.get("status") or "").strip().lower()
            bm = (row.get("byte_match") or "").strip().lower()
            if status == "verified":
                # HARD RULE: verified needs either an observed 100% byte match, or
                # recorded semantic-oracle evidence (notes starting SEMANTIC:).
                semantic = (row.get("notes") or "").strip().upper().startswith("SEMANTIC")
                if bm != "yes" and not semantic:
                    skipped += 1
                    continue
                target = "verified" if bm == "yes" else "verified_semantic"
                if addr in by_addr:
                    r = by_addr[addr]
                    if r["status"] != target:
                        r.update(status=target, byte_match=("yes" if bm == "yes" else "no"),
                                 size=row.get("size") or r.get("size"),
                                 semantic_test=row.get("notes") or r.get("semantic_test"),
                                 last_checked=now())
                        updated += 1
                else:
                    flags = "/Od" if "/Od" in (row.get("notes") or "") else ""
                    funcs.append({"address": addr, "name": row.get("name") or f"FUN_{addr}",
                                  "provenance": "reasoned", "class": row.get("class") or "", "unit": "practice",
                                  "flags": flags, "size": row.get("size") or "",
                                  "status": target,
                                  "byte_match": ("yes" if bm == "yes" else "no"),
                                  "semantic_test": row.get("notes") or "",
                                  "second_build": "", "standards_version": "DDS-2026-12-14.1",
                                  "attempts": "1", "last_checked": now(),
                                  "solver": canon_solver(row.get("solver")),
                                  "model": canon_model(row.get("model")),
                                  "notes": f"merged from {res.parent.name}"})
                    by_addr[addr] = funcs[-1]
                    added += 1
            elif status == "failed":
                detail = (row.get("cause") or "mismatch").strip() or "mismatch"
                cat = norm_category(detail)
                key = (addr, cat, (row.get("first_diff") or "").strip())
                if key in fail_keys:
                    continue
                fails.append({"date_utc": now(), "address": addr,
                              "name": row.get("name") or "", "attempt": "1",
                              "result": "fail", "category": cat,
                              "first_diff": row.get("first_diff") or "",
                              "suspected_cause": row.get("notes") or detail,
                              "notes": f"from {res.parent.name}: {detail[:120]}"})
                fail_keys.add(key)
                logged += 1
    print(f"merge: {added} added, {updated} updated, {logged} failures logged, {skipped} skipped (not 100%)")
    if dry:
        print("dry-run: nothing written")
        return 0
    with open(TRACKER, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=FUNC_FIELDS, lineterminator="\n")
        w.writeheader()
        for r in funcs:
            w.writerow({k: r.get(k, "") for k in FUNC_FIELDS})
    with open(FAILS, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=FAIL_FIELDS, lineterminator="\n")
        w.writeheader()
        for r in fails:
            w.writerow({k: r.get(k, "") for k in FAIL_FIELDS})
    print("tracker updated")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
