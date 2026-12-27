#!/usr/bin/env python3
"""Build the leaderboard page: python tools/make_leaderboard.py FOLDER

Writes FOLDER/index.html from what is on main. Needs only Python and git.
A solved function is credited to the author of the commit that added its file.
"""
import argparse
import csv
import html
import io
import os
import re
import subprocess
import sys
import unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = "https://github.com/mauselol/DrugDealerSim1Decomp"
# The project's own examples, noted as such on the page.
EXAMPLES = {"140474e80", "140477230", "14047b0d0", "14047d610", "1404885f0"}
NOREPLY = re.compile(r"(?:\d+\+)?([^@+]+)@users\.noreply\.github\.com", re.I)
USERNAME = re.compile(r"(?=.{1,39}\Z)[A-Za-z0-9]+(?:-[A-Za-z0-9]+)*")
# NUL separated: it is the one byte a name cannot hold.
LOG = ["log", "--no-renames", "--no-show-signature", "--diff-filter=AD", "--name-status",
       "--reverse", "--format=%x00%H%x00%P%x00%an%x00%ae%x00%cs%x00"]


def die(msg):
    raise SystemExit(f"error: {msg}")


def git(root, *args, check=True):
    r = subprocess.run(["git", "-c", "log.showRoot=true", "-C", str(root), *args], capture_output=True,
                       env={**os.environ, "GIT_TERMINAL_PROMPT": "0"})
    if check and r.returncode:
        # Git's own message is left out: it can quote the remote address, with its access token.
        die(f"git {args[0]} failed")
    return r.stdout.decode("utf-8", "replace") if not r.returncode else None


def need_full_history(root):
    def shallow():
        return git(root, "rev-parse", "--is-shallow-repository").strip() != "false"

    if shallow():
        git(root, "fetch", "--unshallow", "--quiet", "origin", check=False)
        if shallow():
            die("this is a shallow clone and the full history could not be fetched, so the wrong people "
                "would get the credit. Run `git fetch --unshallow`, or clone without --depth.")


def main_ref(root):
    for ref in ("refs/remotes/origin/main", "refs/heads/main"):
        if git(root, "rev-parse", "--verify", "--quiet", ref, check=False):
            return ref
    return "HEAD"


def added(root, *args):
    """{path: commit that added it}, for the paths still there after these commits."""
    parts = git(root, *LOG, *args).split("\0")[1:]
    out = {}
    for i in range(0, len(parts) - 5, 6):
        sha, parents, name, email, date, files = parts[i:i + 6]
        commit = {"parents": parents.split(), "name": name, "email": email, "date": date, "order": i}
        for line in files.strip().splitlines():
            status, path = line.split("\t", 1)
            if status == "A":
                out.setdefault(path, commit)
            else:
                out.pop(path, None)
    return out


def person(name, email):
    """(key, shown name, GitHub username or None). Never returns an e-mail address."""
    m = NOREPLY.fullmatch(email)
    if m and USERNAME.fullmatch(m[1]):
        return ("github", m[1].lower()), m[1], m[1]
    # No control or direction-changing characters, and no address typed in as a name.
    name = "".join(c for c in name if unicodedata.category(c)[0] != "C").strip()
    if not name or re.search(r"[^\s@][@\uff20][^\s@]", name):
        name = "Anonymous"
    name = name[:60]
    return ("name", name), name, None


def solved(root):
    """(solved functions, number of functions, their bytes) on main."""
    need_full_history(root)
    ref = main_ref(root)
    rows = csv.DictReader(io.StringIO(git(root, "show", f"{ref}:functions.csv")))
    game = {r["address"][2:]: r for r in rows if r["kind"] == "game"}
    files = {}
    for path in git(root, "ls-tree", "-r", "--name-only", ref, "--", "src/game").splitlines():
        m = re.fullmatch(r"src/game/([0-9a-f]+)\.cpp", path)
        if m and m[1] in game:
            files[path] = m[1]

    # Along main's own line first. Where a merge brought the file in, look inside the merged branch.
    main = added(root, "--first-parent", "--diff-merges=first-parent", ref, "--", "src/game")
    merged, out = {}, []
    for path, addr in files.items():
        landed = author = main[path]
        first, *others = landed["parents"] or [None]
        if others:
            if first not in merged:
                merged[first] = added(root, "--no-merges", "--topo-order", "--full-history",
                                      *others, f"^{first}", "--", "src/game")
            author = merged[first].get(path, landed)
        out.append({"address": addr, "name": game[addr]["name"], "size": int(game[addr]["size"]),
                    "who": person(author["name"], author["email"]),
                    "date": landed["date"], "order": landed["order"]})
    all_sizes = [int(r["size"]) for r in game.values()]
    return out, len(game), sum(all_sizes), all_sizes


def ranking(functions):
    """[(rank, shown name, username, functions, bytes)]; equal bytes and functions share a rank."""
    people = {}
    for f in sorted(functions, key=lambda f: (f["order"], f["address"])):
        key, shown, user = f["who"]
        p = people.setdefault(key, [shown, user, 0, 0])
        p[0], p[1] = shown, user  # the latest spelling
        p[2] += 1
        p[3] += f["size"]
    out, last, rank = [], None, 0
    for i, (shown, user, count, size) in enumerate(
            sorted(people.values(), key=lambda p: (-p[3], -p[2], p[0].lower())), 1):
        if (size, count) != last:
            last, rank = (size, count), i
        out.append((rank, shown, user, count, size))
    return out


SIZE_RANGES = [
    (1, 16, "1\u201316"),
    (17, 32, "17\u201332"),
    (33, 64, "33\u201364"),
    (65, 128, "65\u2013128"),
    (129, 256, "129\u2013256"),
    (257, 512, "257\u2013512"),
    (513, 1024, "513\u20131,024"),
    (1025, 2048, "1,025\u20132,048"),
    (2049, None, "Over 2,048"),
]


def size_rows(functions, all_sizes):
    rows = []
    for lo, hi, label in SIZE_RANGES:
        total = sum(1 for s in all_sizes if s >= lo and (hi is None or s <= hi))
        if not total:
            continue
        done = sum(1 for f in functions if f["size"] >= lo and (hi is None or f["size"] <= hi))
        rows.append((label, done, total))
    return rows


def who(shown, user):
    name = f"<bdi>{html.escape(shown)}</bdi>"
    return f'<a href="https://github.com/{user}" rel="noreferrer">{name}</a>' if user else name


def bar(label, done, total):
    share = done / total if total else 0
    return (f'<p><span class="label">{label}</span><br>{done:,} of {total:,} ({share:.1%})</p>\n'
            f'<div class="bar" role="progressbar" aria-label="{label} solved" aria-valuemin="0" '
            f'aria-valuemax="{total}" aria-valuenow="{done}"><i style="width:{share:.2%}"></i></div>\n')


def table(heads, rows, empty):
    if not rows:
        return f"<p>{empty}</p>\n"
    head = "".join(f'<th scope="col"{c}>{h}</th>' for h, c in heads)
    body = "".join("<tr>" + "".join(f"<td{c}>{v}</td>" for v, (_, c) in zip(row, heads)) + "</tr>\n"
                   for row in rows)
    return f'<div class="wide"><table>\n<thead><tr>{head}</tr></thead>\n<tbody>\n{body}</tbody>\n</table></div>\n'


PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="referrer" content="no-referrer">
<meta name="color-scheme" content="dark">
<meta name="theme-color" content="#080b0d">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; style-src 'unsafe-inline'; img-src data:">
<link rel="icon" href="data:,">
<title>Drug Dealer Simulator decompilation: leaderboard</title>
<style>
:root { color-scheme: dark; --bg: #080b0d; --panel: #0f1519; --fg: #f1f2ee; --dim: #9babb0; --accent: #ffb23e;
  --on-accent: #1a1102; --line: #222c31;
  --sans: Archivo, system-ui, sans-serif; --mono: "Geist Mono", ui-monospace, monospace; }
body { margin: 0 auto; max-width: 46rem; padding: 2rem 1rem; background: var(--bg); color: var(--fg);
  font: 1rem/1.55 var(--sans); }
h1 { font-size: 2rem; font-weight: 800; line-height: 1.15; margin: .3rem 0 1rem; }
h2 { font-size: 1.25rem; font-weight: 700; margin: 0 0 .8rem; }
a { color: var(--accent); }
a:focus-visible { outline: 2px solid var(--accent); outline-offset: 2px; }
.label, th { font: .72rem/1.4 var(--mono); letter-spacing: .14em; text-transform: uppercase; color: var(--dim); }
section { background: var(--panel); border: 1px solid var(--line); border-radius: 18px; padding: 1.25rem;
  margin-top: 1rem; }
.help { border-radius: 10px; border: 1px solid var(--line); padding: .8rem 1rem; }
.button { display: inline-block; background: var(--accent); color: var(--on-accent); font-weight: 700;
  text-decoration: none; border-radius: 6px; padding: .45rem .9rem; margin-right: .8rem; }
.button:focus-visible { outline-color: var(--fg); }
.bar { height: .8rem; border: 1px solid #5d6e75; border-radius: 6px; overflow: hidden; }
.bar i { display: block; height: 100%; background: var(--accent); }
.wide { overflow-x: auto; }
table { width: 100%; border-collapse: collapse; }
th, td { padding: .5rem .3rem; border-bottom: 1px solid var(--line); text-align: left; vertical-align: top;
  overflow-wrap: anywhere; }
th { font-weight: 500; vertical-align: bottom; }
tbody tr:last-child td { border-bottom: 0; }
small, footer { color: var(--dim); }
.n { text-align: right; white-space: nowrap; overflow-wrap: normal; font-family: var(--mono); font-size: .9em; }
th.n { white-space: normal; font-size: .72rem; }
th.n:first-child, td.n:first-child { width: 1%; text-align: left; padding-right: 1rem; }
footer { margin-top: 2rem; }
@media (max-width: 30rem) {
  body { font-size: .9rem; }
  h1 { font-size: 1.5rem; }
  section { padding: 1rem .7rem; border-radius: 10px; }
  th { letter-spacing: .06em; }
}
</style>
</head>
<body>
<header>
<div class="label">Fan decompilation project</div>
<h1>Drug Dealer Simulator decompilation: leaderboard</h1>
<p>We are turning the game's own C++ code back into readable source, one function at a time. A function counts
when our C++ compiles to exactly the same bytes as the game's.</p>
<p><a class="button" href="@REPO@">The project on GitHub</a></p>
<p class="help"><b>How to help:</b> follow <a href="@REPO@#start">the start guide</a>, solve a function and send a
pull request. You need your own copy of the game.</p>
</header>
<main>
<section>
<h2>Progress</h2>
@PROGRESS@</section>
<section>
<h2>By size</h2>
<p>Small functions are usually easier to do first. This shows how many are done in each size group.</p>
@SIZES@</section>
<section>
<h2>Ranking</h2>
@RANKING@</section>
<section>
<h2>Latest solved</h2>
@LATEST@@NOTE@</section>
</main>
<footer><p>A fan project, not affiliated with or endorsed by the makers of the game.</p></footer>
</body>
</html>
"""


def page(functions, total, total_bytes, all_sizes):
    number = ' class="n"'
    progress = (bar("Functions", len(functions), total)
                + bar("Bytes", sum(f["size"] for f in functions), total_bytes))
    sizes = table([("Size in bytes", ""), ("Solved", number), ("%", number)],
                  [(label, f"{done:,} of {n:,}",
                    f'{done / n:.1%}'
                    f'<div class="bar" role="progressbar" aria-label="{html.escape(label)} bytes: functions solved" '
                    f'aria-valuemin="0" aria-valuemax="{n}" aria-valuenow="{done}">'
                    f'<i style="width:{done / n:.2%}"></i></div>')
                   for label, done, n in size_rows(functions, all_sizes)],
                  "No functions yet.")
    ranks = table([("Rank", number), ("Name", ""), ("Functions", number), ("Bytes", number)],
                  [(rank, who(shown, user), f"{count:,}", f"{size:,}")
                   for rank, shown, user, count, size in ranking(functions)], "Nothing solved yet.")
    latest = sorted(functions, key=lambda f: (-f["order"], f["address"]))[:10]
    latest = table([("Function, who and date", ""), ("Bytes", number)],
                   [(html.escape(f["name"] or "0x" + f["address"])
                     + (" <small>(example)</small>" if f["address"] in EXAMPLES else "")
                     + f"<br><small>{who(*f['who'][1:])} on {f['date']}</small>",
                     f"{f['size']:,}") for f in latest], "Nothing solved yet.")
    examples = sum(f["address"] in EXAMPLES for f in functions)
    note = (f"<p><small>{examples} of the solved functions are the project's own examples. They count for their "
            "author like any other.</small></p>\n" if examples else "")
    out = PAGE.replace("@REPO@", REPO)
    # One pass, so that a name holding a placeholder stays as it is.
    parts = {"@PROGRESS@": progress, "@SIZES@": sizes, "@RANKING@": ranks, "@LATEST@": latest, "@NOTE@": note}
    return re.sub("|".join(parts), lambda m: parts[m[0]], out)


def build(root, folder):
    functions, total, total_bytes, all_sizes = solved(root)
    out = Path(folder) / "index.html"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(page(functions, total, total_bytes, all_sizes), "utf-8", newline="\n")
    return out, len(functions), total


def main():
    ap = argparse.ArgumentParser(description="Build the leaderboard page.")
    ap.add_argument("folder", help="where to write index.html")
    out, done, total = build(ROOT, ap.parse_args().folder)
    print(f"wrote {out.name}: {done} of {total} functions solved")


if __name__ == "__main__":
    main()
