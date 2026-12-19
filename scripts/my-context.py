"""Print the real context size of a session's last request and compare it with a threshold.

The session-level token counters are cumulative over every request, so they do not
represent context; the newest assistant message's input + cache-read does.

Usage: my-context.py [--session ses_...] [--threshold N]
Defaults: session = $OPENCODE_SESSION_ID, threshold = 250000.
Exit code: 0 under the threshold, 1 at/over it.
"""
import argparse
import json
import os
import sqlite3

DB = "file:" + os.path.expanduser("~").replace("\\", "/") + "/.local/share/opencode/opencode.db?mode=ro"


def last_request_ctx(con, sid):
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
    return 0


ap = argparse.ArgumentParser()
ap.add_argument("--session", default=os.environ.get("OPENCODE_SESSION_ID", ""))
ap.add_argument("--threshold", type=int, default=250000)
a = ap.parse_args()
if not a.session:
    raise SystemExit("no session id (pass --session or set OPENCODE_SESSION_ID)")
con = sqlite3.connect(DB, uri=True)
ctx = last_request_ctx(con, a.session)
print(f"ctx_last={ctx} threshold={a.threshold} {'OVER' if ctx >= a.threshold else 'under'}")
raise SystemExit(1 if ctx >= a.threshold else 0)
