#!/usr/bin/env python3
"""
20-solver-check.py - one-shot health check for the running solver roster.

Reads (read-only):
  - %USERPROFILE%\\.local\\share\\opencode\\opencode.db   (session tokens/state)
  - C:\\dds-root\\dds-decomp\\subagents\\roster-*\\results.csv          (per-solver rows)
  - C:\\dds-root\\dds-decomp\\subagents\\handoff\\slice-*\\results*.csv (Freebuff submissions)
  - C:\\drugdealersimdecomp\\tracker\\functions.csv          (what is already official)

Prints a compact report: per active solver session -> workspace, model, BUSY/STUCK,
minutes since last update, context proxy (input + cache-read tokens), results rows;
then Freebuff slices with unmerged clean rows and any other unmerged solver rows.

STUCK = session has no time_idle yet and nothing was written for >= --stuck-min
minutes. Exit code 0 always; the caller decides what to interrupt.
"""
import argparse
import csv
import json
import os
import sqlite3
import time
from datetime import datetime, timezone
from pathlib import Path

DB = "file:" + os.path.expanduser("~").replace("\\", "/") + "/.local/share/opencode/opencode.db?mode=ro"
SUB = Path(r"C:\dds-root\dds-decomp\subagents")
ALT = Path(r"C:\Users\Marius\AppData\Local\Temp\opencode")
TRACKER = Path(r"C:\drugdealersimdecomp\tracker\functions.csv")


def canon(s):
    s = (s or "").strip().lower()
    if not s:
        return ""
    try:
        return f"0x{int(s, 16):x}"
    except ValueError:
        return ""


def _exists(p):
    try:
        return Path(p).exists()
    except OSError:
        return False


def load_tracker():
    addrs = set()
    if TRACKER.exists():
        for r in csv.DictReader(open(TRACKER, encoding="utf-8")):
            a = canon(r.get("address"))
            if a:
                addrs.add(a)
    return addrs


def last_request_ctx(con, sid):
    """Context size at the last request = input + cache-read of the newest assistant message.

    The session-level token counters are cumulative over every request, so summing them
    overstates context by orders of magnitude; the last message's tokens are the real
    context the model saw.
    """
    try:
        for (data,) in con.execute(
                "select data from session_message where session_id=? and type='assistant' "
                "order by seq desc limit 20", (sid,)):
            try:
                d = json.loads(data) if data else {}
            except Exception:
                continue
            tok = d.get("tokens")
            if tok:
                cache = tok.get("cache") or {}
                return int(tok.get("input") or 0) + int(cache.get("read") or 0)
    except Exception:
        pass
    return 0


def results_counts(ws: Path):
    v = f = 0
    for rf in ws.glob("results*.csv"):
        try:
            for r in csv.DictReader(open(rf, encoding="utf-8")):
                st = (r.get("status") or "").strip().lower()
                if st == "verified":
                    v += 1
                elif st == "failed":
                    f += 1
        except Exception:
            continue
    return v, f


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stuck-min", type=int, default=15)
    ap.add_argument("--all", action="store_true", help="also show idle sessions from today")
    args = ap.parse_args()

    now_ms = time.time() * 1000
    con = sqlite3.connect(DB, uri=True)
    rows = list(con.execute(
        "select id, title, model, tokens_input, tokens_output, tokens_cache_read, "
        "time_created, time_updated, time_idle from session_v2 where title like 'Solve %' or title like 'Finish %' order by time_updated desc"))
    tracked = load_tracker()

    active, stuck = [], []
    lines = []
    for sid, title, model, tin, tout, tcache, tcreated, tupd, tidle in rows:
        age = (now_ms - (tupd or 0)) / 60000.0
        run_min = (now_ms - (tcreated or now_ms)) / 60000.0
        is_active = tidle is None
        if not is_active and not args.all:
            continue
        word = (title or "").split()[-1]
        cands = [SUB / f"roster-{word}", SUB / f"solve-roster-{word}", SUB / f"solve-{word}",
                 ALT / f"roster-{word}", ALT / f"solve-roster-{word}", ALT / f"solve-{word}"]
        ws, last = cands[0], 0
        for c in cands:
            if not _exists(c):
                continue
            newest = 0
            for p in c.rglob("*"):
                if p.is_file():
                    try:
                        newest = max(newest, p.stat().st_mtime)
                    except OSError:
                        pass
            marker = c / ".spawned"
            if marker.exists():
                try:
                    newest = max(newest, marker.stat().st_mtime)
                except OSError:
                    pass
            if newest > last:
                ws, last = c, newest
        ws_ok = last > 0
        v, f = results_counts(ws) if ws_ok else (0, 0)
        file_age = (time.time() - last) / 60 if last else 0.0
        if os.environ.get("SOLVERCHECK_DEBUG"):
            print(f"DBG {sid} word={word!r} ws={ws} ws_ok={ws_ok} last={last} file_age={file_age:.1f}", flush=True)
        state = "BUSY"
        if is_active and (age >= args.stuck_min or file_age >= args.stuck_min):
            state = "STUCK"
            stuck.append((sid, ws.name))
        elif not is_active:
            state = "IDLE"
        if is_active:
            active.append(sid)
        try:
            m = model or "{}"
            mj = json.loads(m)
            mname = f"{mj.get('providerID','?')}/{mj.get('id','?')}"
        except Exception:
            mname = model or "?"
        ctx = last_request_ctx(con, sid)
        lines.append((sid, ws.name, mname, state, file_age, ctx, v, f))

    stamp = datetime.now().strftime("%Y-%m-%d %H:%M")
    print(f"[{stamp}] sessions: active={len(active)} stuck={len(stuck)}")
    print(f"{'session':<34}{'workspace':<13}{'state':<7}{'no_file_min':>11}{'ctx_last':>10}{'v':>4}{'f':>4}  model")
    for sid, ws, mname, state, file_age, ctx, v, f in lines:
        print(f"{sid:<34}{ws:<13}{state:<7}{file_age:>11.1f}{ctx:>10,}{v:>4}{f:>4}  {mname}")

    if stuck:
        print("STUCK:", " ".join(sid for sid, _ in stuck))

    fb = []
    try:
        handoff_files = sorted((SUB / "handoff").glob("slice-*/results*.csv"))
    except OSError:
        handoff_files = []
    for rf in handoff_files:
        try:
            pend = 0
            for r in csv.DictReader(open(rf, encoding="utf-8")):
                if canon(r.get("addr")) in tracked:
                    continue
                if (r.get("status") or "").strip().lower() != "verified":
                    continue
                bm = (r.get("byte_match") or "").strip().lower()
                sem = (r.get("notes") or "").strip().upper().startswith("SEMANTIC")
                if bm == "yes" or sem:
                    pend += 1
            if pend:
                fb.append(f"{rf.parent.name}={pend}")
        except Exception:
            continue
    print("FREEBUFF-PENDING:", " ".join(fb) if fb else "none")


if __name__ == "__main__":
    main()
