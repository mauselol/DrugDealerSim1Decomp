#!/usr/bin/env python3
"""Build the leaderboard page: python tools/make_leaderboard.py FOLDER

Writes FOLDER/index.html and FOLDER/img from what is on main. Needs only Python and git.
A solved function is credited to the author of the commit that added its file.
"""
import argparse
import base64
import csv
import hashlib
import html
import io
import os
import re
import shutil
import subprocess
import sys
import tarfile
import unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = "https://github.com/mauselol/DrugDealerSim1Decomp"
# Pictures the page shows, copied next to it. See tools/site/README.md for whose they are.
PICTURES = Path(__file__).resolve().parent / "site"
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


TOPIC_ORDER = [
    "Drugs and body effects", "Addiction and tolerance", "Saving", "Weather and time",
    "Economy and contacts", "Police", "Upgrades and buildings", "Lockpicking", "Trains",
    "Game world and startup", "Helpers and containers", "Unknown",
]
DRUG_EVIDENCE = {"0x14047ec30", "0x14047f3a0", "0x14047fff0", "0x140480330"}
# Ordered: label regex or class prefix. Evidence is the csv name, the "// name:" line,
# includes, and class names used in the function's src/game or attempts file.
TOPIC_RULES = [
    ("Helpers and containers", (),
     r"^(tarray|tmap|free[a-z]|destroy(set|effectset)?elements$|emptysetelements$|allocatememory|"
     r"freememory|lerp$|inverselerp$|frictioncurve$|evaltimecurve$|substancefloatmap|setbit_autocleanup$)"),
    ("Helpers and containers", ("UDdsSteamHelpersFunctionLibrary",), r"(^|::)(getconfigbool|setconfigbool)$"),
    ("Saving", ("ACepSaveTester",), r"(save|load|snapshot|store|restore)"),
    ("Police", (), r"(police|arrest)"),
    ("Lockpicking", ("ALockpickPuzzle",), r"lockpick"),
    ("Trains", ("ATrain",), r"\btrain"),
    ("Economy and contacts", ("ATS_Manager", "ATS_TunnelEntrence", "FTS_"), None),
    ("Upgrades and buildings", ("ABU_", "FBU_"), None),
    ("Economy and contacts", (), r"(connection|entrence|entrance|tunnel|raid|money|price|paydata|tsmanager)"),
    ("Upgrades and buildings", (), r"(upgrade|building)"),
    ("Addiction and tolerance", ("UAddictionComp", "FAddictionMark", "UHumanoidComponent"),
     r"(addict|toleran)"),
    ("Drugs and body effects", ("AActiveSubstance", "ASubstancesAndEffects", "ATriggeredDrugEffect", "AAS_",
     "ATDE_", "UAbsorbedSubstance", "UAbsorbedSubstanceComp", "UAbsorbedSubstancesComponent",
     "UDrugsEffectsBase", "FDrugsSubData", "FSubstanceMeta", "UEB_", "USDB_BodyHealth", "USDB_BodyHealthComp"),
     r"(drug|substance|concentration|purity|quality|absorbed)"),
    ("Weather and time", ("AWorldTimeAndConditions", "AWorldTimeAndConditionsCurFactors", "ATimeProfile",
     "ACepWeatherProfile", "AWeatherProfile", "UCepWeatherComponent", "ASeasonAstral", "USeasonAstralComponent",
     "ASeasonProfile", "UWTACFactorsComponent", "UDayConditionsLogger", "AAstralProfile", "AAirProfile",
     "UAirComponent", "UWeatherHuman", "AWorldPhysicsConsts", "UWorldPhysicsComponent"),
     r"(weather|time|sun|moon|rain|fog|cloud|season|astral|sky|brightness|heat|orbit|hour|minute|second|day|night|"
     r"wtac|temperature|atmosphere)"),
    ("Game world and startup", ("UNextSingleton", "ANextSingletonWorldHelper", "UNextSingletonLibrary"),
     r"^(resetnextsingletonglobal|getsingleton)$"),
]


def classify_topic(addr, name, comment_name="", incs=(), code=""):
    label = name or (comment_name if comment_name and not re.match(r"^(Unknown_|sub_)", comment_name) else "")
    low = label.lower()
    classes = set(re.findall(r"\b([AUF][A-Z][A-Za-z0-9_]*)\b",
                             " ".join([name, comment_name, " ".join(incs), code])))
    inc_bases = {os.path.basename(i) for i in incs}
    if addr in DRUG_EVIDENCE:
        return "Drugs and body effects"
    containers = {"FIntSet.h", "FSetBitIterator.h", "FStringIntMap.h", "FTriggeredEffectSet.h"}
    if (not label and (inc_bases & containers)
            and inc_bases <= containers | {"core.h", "intrin.h"}):
        return "Helpers and containers"
    for topic, prefixes, pattern in TOPIC_RULES:
        if (prefixes and any(c.startswith(prefixes) for c in classes)) or (pattern and re.search(pattern, low)):
            return topic
    if any(c.startswith("UShiroBlueprint") for c in classes) and re.search(
            r"::(fastproportions|simplegrid|weightedarrayrand)$", low):
        return "Helpers and containers"
    return "Unknown"


def topic_sources(root, ref):
    texts = {}
    env = {**os.environ, "GIT_TERMINAL_PROMPT": "0"}
    for folder in ("src/game", "attempts"):
        r = subprocess.run(["git", "-C", str(root), "archive", "--format=tar", ref, "--", folder],
                           capture_output=True, env=env)
        if r.returncode:
            continue
        with tarfile.open(fileobj=io.BytesIO(r.stdout)) as tar:
            for member in tar.getmembers():
                if member.isfile():
                    f = tar.extractfile(member)
                    if f:
                        texts[member.name] = f.read().decode("utf-8", "replace")
    return texts


def topic_evidence(raw):
    m = re.search(r"^// name:\s*(.+)$", raw, re.M)
    comment = m.group(1).strip() if m else ""
    incs = [x.replace("\\", "/") for x in re.findall(r'^#include\s+["<]([^">]+)', raw, re.M)]
    code = "\n".join(re.sub(r"//.*", "", ln) for ln in raw.splitlines())
    return comment, incs, code


def shown_name(official, comment):
    """The listed name, else the one a solver wrote in the file, marked as a guess."""
    if official or not comment or comment.startswith("sub_") or "Unknown_" in comment:
        return official
    return f"{comment} (guess)"


def topics(root, solved_addresses=None):
    """{topic: [{"address", "name", "solved"}]} for every game function, once."""
    ref = main_ref(root)
    rows = csv.DictReader(io.StringIO(git(root, "show", f"{ref}:functions.csv")))
    game = [r for r in rows if r["kind"] == "game"]
    sources = topic_sources(root, ref)
    solved_set = ({a.lower()[2:] if a.lower().startswith("0x") else a.lower()
                   for a in solved_addresses} if solved_addresses is not None else None)
    out = {t: [] for t in TOPIC_ORDER}
    for r in game:
        shown_addr = (r["address"] or "").strip()
        addr = shown_addr.lower()
        hex_addr = addr[2:] if addr.startswith("0x") else addr
        solved_file = f"src/game/{hex_addr}.cpp"
        raw = sources.get(solved_file) if solved_file in sources else sources.get(f"attempts/{hex_addr}.cpp", "")
        comment, incs, code = topic_evidence(raw or "")
        topic = classify_topic(addr, (r.get("name") or "").strip(), comment, incs, code)
        done = (hex_addr in solved_set) if solved_set is not None else solved_file in sources
        out[topic].append({"address": shown_addr, "name": shown_name((r.get("name") or "").strip(), comment),
                           "solved": done, "size": int(r["size"])})
    return out


# Street names for the district map. The real topic name is always shown beside them.
DISTRICTS = {
    "Drugs and body effects": "The Lab", "Addiction and tolerance": "Rehab Row", "Saving": "Safehouse",
    "Weather and time": "Skyline Heights", "Economy and contacts": "The Market", "Police": "The Precinct",
    "Upgrades and buildings": "Hideout Works", "Lockpicking": "Back Alley", "Trains": "Rail Yard",
    "Game world and startup": "Downtown", "Helpers and containers": "The Warehouse", "Unknown": "No Man's Land",
}
PACKAGES = {"1\u201316": "Crumbs", "17\u201332": "Pinch", "33\u201364": "Baggie", "65\u2013128": "Pouch",
            "129\u2013256": "Parcel", "257\u2013512": "Brick", "513\u20131,024": "Crate",
            "1,025\u20132,048": "Pallet", "Over 2,048": "Container"}
TITLES = ["Kingpin", "Lieutenant", "Supplier"]
NUMBER = ' class="n"'


def bar(label, done, total, shown=None):
    share = done / total if total else 0
    return (f'<div class="bar" role="progressbar" aria-label="{shown or label} solved" aria-valuemin="0" '
            f'aria-valuemax="{total}" aria-valuenow="{done}"><i style="width:{share:.2%}"></i></div>')


def meter(label, hint, done, total):
    share = done / total if total else 0
    return (f'<div class="meter"><p><span class="label">{label}</span><small>{hint}</small></p>'
            f'<p class="big">{share:.1%}</p><p class="of">{done:,} of {total:,}</p>'
            f'{bar(label, done, total)}</div>\n')


def table(heads, rows, empty, kind=""):
    if not rows:
        return f"<p>{empty}</p>\n"
    head = "".join(f'<th scope="col"{c}>{h}</th>' for h, c in heads)
    body = "".join("<tr>" + "".join(f"<td{c}>{v}</td>" for v, (_, c) in zip(row, heads)) + "</tr>\n"
                   for row in rows)
    return (f'<div class="wide"><table{kind}>\n<thead><tr>{head}</tr></thead>\n'
            f'<tbody>\n{body}</tbody>\n</table></div>\n')


def who(shown, user):
    name = f"<bdi>{html.escape(shown)}</bdi>"
    return f'<a href="https://github.com/{user}" rel="noreferrer">{name}</a>' if user else name


def stash(topic_data, functions):
    """One small bag for every game function, in address order; the solved ones are lit.

    The data- attributes are what SCRIPT writes on the tag it shows for a square."""
    items = sorted((f for v in topic_data.values() for f in v), key=lambda f: f["address"].lower())
    if not items:
        return ""
    solvers = {f["address"].lower(): f["who"][1] for f in functions}
    done = sum(f["solved"] for f in items)
    cells = []
    for i, f in enumerate(items):
        solver = solvers.get(f["address"][2:].lower())
        cells.append(
            f'<i{" class=on" if f["solved"] else ""} tabindex="{0 if i == 0 else -1}" '
            f'data-a="{html.escape(f["address"])}" data-n="{html.escape(f["name"] or "No name yet")}" '
            f'data-b="{f["size"]:,}"' + (f' data-w="{html.escape(solver)}"' if solver else "") + "></i>")
    return (f'<p class="legend"><span><i class="on"></i> {done:,} bagged</span>'
            f'<span><i></i> {len(items) - done:,} still on the street</span></p>\n'
            f'<div class="stash" role="group" aria-label="One square per function: {done:,} of {len(items):,} '
            f'solved. Use the arrow keys to move between them.">{"".join(cells)}</div>\n'
            f'<p><small>One square per function, in address order. Point at, tap or arrow-key through the squares '
            f'to see which each one is.</small></p>\n')


def topic_section(topic_data):
    total = sum(len(v) for v in topic_data.values())
    blocks, details = [], []
    for i, topic in enumerate(TOPIC_ORDER):
        items = sorted(topic_data.get(topic, []), key=lambda f: f["address"].lower())
        if not items:
            continue
        done, n = sum(f["solved"] for f in items), len(items)
        name = html.escape(topic)
        street = html.escape(DISTRICTS[topic])
        size = " big-block" if n * 7 >= total else ""
        held = " held" if done == n else ""
        blocks.append(
            f'<li class="block{size}{held}"><a href="#list-{i}"><span class="street">{street}</span>'
            f'<span class="topic">{name}</span><span class="share">{done / n:.1%}</span>'
            f'<span class="count">{done:,} of {n:,}</span></a>{bar(name, done, n)}</li>\n')
        body = "".join(
            f'<tr{"" if f["solved"] else " class=open"}><td class="addr">{html.escape(f["address"])}</td>'
            f"<td>{html.escape(f['name'] or 'No name yet')}</td>"
            f"<td class=\"state\">{'Solved' if f['solved'] else 'Not solved yet'}</td></tr>\n" for f in items)
        details.append(
            f'<details><summary><span>{name}</span> <small>{done:,} of {n:,} solved</small></summary>'
            f'<div class="wide" id="list-{i}"><table class="list"><thead><tr><th scope="col">Address</th>'
            f'<th scope="col">Name</th><th scope="col">Status</th></tr></thead>'
            f"<tbody>\n{body}</tbody></table></div></details>\n")
    if not blocks:
        return "<p>No functions yet.</p>\n"
    note = (f'<p><small>Tap a district to open its list. This is an approximate grouping: each function is placed '
            f'in one topic by its name and the classes and headers in its file. Every game function is counted '
            f'once, so the topic totals add up to {total:,}. A name marked (guess) was chosen by a solver and is '
            f'not from the game.</small></p>\n')
    return (note + f'<ul class="map">\n{"".join(blocks)}</ul>\n'
            f'<div class="files"><h3>District files</h3>\n' + "".join(details) + "</div>\n")


def equivalents(root, solved_addresses=()):
    """Confirmed and candidate equivalent records on main. Never added to solved counts."""
    ref = main_ref(root)
    out = {"confirmed": [], "candidates": []}
    rows = csv.DictReader(io.StringIO(git(root, "show", f"{ref}:functions.csv")))
    game = {r["address"].lower().removeprefix("0x"): r for r in rows if r["kind"] == "game"}
    solved = {a.lower().removeprefix("0x") for a in solved_addresses}
    paths = [p for p in git(root, "ls-tree", "-r", "--name-only", ref, "--", "attempts").splitlines()
             if re.fullmatch(r"attempts/([0-9a-z]+)\.equiv", p)]
    for path in paths:
        addr = path.rsplit("/", 1)[1].split(".", 1)[0]
        if addr not in game or addr in solved:
            continue
        text = git(root, "show", f"{ref}:{path}")
        fields, differences, in_diff = {}, [], False
        for line in text.replace("\r\n", "\n").replace("\r", "\n").lstrip("\ufeff").split("\n"):
            if in_diff:
                if line.strip():
                    differences.append(line.strip())
                continue
            if line.strip() == "differences:":
                in_diff = True
                continue
            m = re.fullmatch(r"([a-z0-9-]+):[ \t]*(.*)", line)
            if m:
                fields[m[1]] = m[2].strip()
        state = fields.get("state")
        author = fields.get("author", "").strip()
        reviewer = fields.get("reviewer", "pending").strip()
        draft = fields.get("draft")
        if state not in ("candidate", "confirmed") or not author or not differences:
            continue
        if not re.fullmatch(r"[0-9a-fA-F]{7,40}", fields.get("revision", "")):
            continue
        if state == "confirmed" and (not reviewer or reviewer.lower() in ("pending", "none", "unknown")
                                     or reviewer.lower() == author.lower()):
            continue
        if (draft != f"attempts/{addr}.cpp" or not fields.get("function", "").strip()
                or fields.get("address", "").lower() != f"0x{addr}"
                or any(not re.fullmatch(r"[0-9a-f]{64}", fields.get(k, ""))
                       for k in ("draft-sha256", "inputs-sha256", "result-sha256"))):
            continue
        draft_text = git(root, "show", f"{ref}:{draft}", check=False)
        if draft_text is None:
            continue
        draft_text = draft_text.replace("\r\n", "\n").replace("\r", "\n").lstrip("\ufeff")
        if hashlib.sha256(draft_text.encode("utf-8")).hexdigest() != fields["draft-sha256"]:
            continue
        out[state].append(addr)
    return out


def phone(functions, total, total_bytes):
    """A burner phone that texts the current numbers."""
    size = sum(f["size"] for f in functions)
    left = total - len(functions)
    texts = [("them", "where we at?"),
             ("me", f"<b>{len(functions):,}</b> of {total:,} functions bagged. {left:,} left."),
             ("them", "and by weight?"),
             ("me", f"<b>{size / total_bytes if total_bytes else 0:.1%}</b> of the bytes. "
                    f"the big ones are still out there.")]
    if functions:
        last = max(functions, key=lambda f: (f["order"], f["address"]))
        texts.append(("them", f'last drop: <bdi>{html.escape(last["name"] or "0x" + last["address"])}</bdi>, '
                              f'by <bdi>{html.escape(last["who"][1])}</bdi>'))
    return ('<aside class="phone" aria-label="Progress in short"><div class="screen">'
            '<p class="status"><span>NO SIM \u00b7 BURNER</span><span class="batt"></span></p>'
            + "".join(f'<p class="sms {side}">{text}</p>' for side, text in texts)
            + '</div><div class="keys" aria-hidden="true">' + "<i></i>" * 9 + "</div></aside>")


# The page's only script: one evidence tag, shared by all the squares. The Content-Security-Policy allows exactly
# this text, by its hash.
SCRIPT = """
(() => {
  const grid = document.querySelector('.stash');
  if (!grid) return;
  const cells = [...grid.children], tag = document.getElementById('tag'), nav = document.querySelector('nav');
  let now = null, pinned = false;
  const line = (kind, text) => {
    const e = document.createElement('span');
    e.className = kind;
    e.textContent = text;
    tag.append(e);
  };
  const place = () => {
    if (!now) return;
    const r = now.getBoundingClientRect(), width = document.documentElement.clientWidth, gap = 10;
    const top = nav.getBoundingClientRect().bottom;
    tag.hidden = r.bottom < Math.max(top, 0) || r.top > innerHeight;
    if (tag.hidden) return;
    const w = tag.offsetWidth, h = tag.offsetHeight, middle = r.left + r.width / 2;
    const left = Math.max(8, Math.min(middle - w / 2, width - w - 8));
    let y = r.top - h - gap;
    const below = y < Math.max(top, 0) + 4;
    if (below) y = r.bottom + gap;
    tag.classList.toggle('below', below);
    tag.style.left = left + 'px';
    tag.style.top = Math.max(4, Math.min(y, innerHeight - h - 4)) + 'px';
    tag.style.setProperty('--at', Math.max(14, Math.min(middle - left, w - 14)) + 'px');
  };
  const hide = () => {
    if (now) now.classList.remove('sel');
    now = null;
    pinned = false;
    tag.hidden = true;
  };
  const show = cell => {
    if (now === cell) return place();
    hide();
    now = cell;
    cell.classList.add('sel');
    const d = cell.dataset, solved = cell.classList.contains('on');
    tag.textContent = '';
    line('no', 'Evidence ' + d.a);
    line('what', d.n);
    line('row', 'Size: ' + d.b + ' bytes');
    line('row', 'Solver: ' + (d.w || (solved ? 'unknown' : 'nobody yet')));
    line('seal' + (solved ? '' : ' open'), solved ? 'Solved' : 'Not solved yet');
    cell.setAttribute('role', 'img');
    cell.setAttribute('aria-label', [d.n, d.b + ' bytes', solved ? 'solved' : 'not solved yet',
      d.w ? 'by ' + d.w : '', d.a].filter(Boolean).join(', '));
    tag.hidden = false;
    place();
  };
  const under = e => e.target.parentNode === grid ? e.target : null;
  grid.addEventListener('pointerover', e => { if (e.pointerType === 'mouse' && under(e)) show(e.target); });
  grid.addEventListener('pointerleave', e => {
    if (e.pointerType !== 'mouse' || pinned) return;
    if (grid.contains(document.activeElement)) show(document.activeElement);
    else hide();
  });
  grid.addEventListener('click', e => {
    let cell = under(e);
    if (!cell) {
      // A finger often lands between two small squares: take the nearest.
      let best = 144;
      for (const c of cells) {
        const r = c.getBoundingClientRect();
        const d = (r.left + r.width / 2 - e.clientX) ** 2 + (r.top + r.height / 2 - e.clientY) ** 2;
        if (d < best) { best = d; cell = c; }
      }
    }
    if (!cell) return;
    cell.focus({preventScroll: true});
    show(cell);
    pinned = true;
  });
  grid.addEventListener('focusin', e => {
    if (!under(e)) return;
    for (const c of grid.querySelectorAll('[tabindex="0"]')) c.tabIndex = -1;
    e.target.tabIndex = 0;
    show(e.target);
  });
  grid.addEventListener('focusout', e => { if (!grid.contains(e.relatedTarget)) hide(); });
  grid.addEventListener('keydown', e => {
    const at = cells.indexOf(e.target);
    if (at < 0 || e.altKey || e.ctrlKey || e.metaKey) return;
    if (e.key === 'Escape') return hide();
    let across = cells.findIndex(c => c.offsetTop !== cells[0].offsetTop);
    if (across < 0) across = cells.length;
    const to = {ArrowLeft: at - 1, ArrowRight: at + 1, ArrowUp: at - across, ArrowDown: at + across,
      Home: 0, End: cells.length - 1}[e.key];
    if (to === undefined) return;
    e.preventDefault();
    if (cells[to]) cells[to].focus();
  });
  document.addEventListener('pointerdown', e => { if (!grid.contains(e.target)) hide(); });
  document.addEventListener('keydown', e => { if (e.key === 'Escape') hide(); });
  addEventListener('scroll', place, {passive: true});
  addEventListener('resize', place);
})();
"""


PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="referrer" content="no-referrer">
<meta name="color-scheme" content="dark">
<meta name="theme-color" content="#141811">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; script-src 'sha256-@HASH@'; style-src 'unsafe-inline'; img-src 'self' data:">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='7' fill='%23141811'/%3E%3Cpath d='M9 7h14l-2 5 3 4v9a2 2 0 0 1-2 2H10a2 2 0 0 1-2-2v-9l3-4z' fill='none' stroke='%23c3141b' stroke-width='2.5'/%3E%3Cpath d='M11 19h10v5H11z' fill='%23a8cc58'/%3E%3C/svg%3E">
<title>Drug Dealer Simulator decompilation: leaderboard</title>
<style>
/* Colours and shapes follow the game's key art: inked outlines, olive and teal, burnt orange, a red stamp. */
:root { color-scheme: dark; --bg: #141811; --panel: #212719; --fg: #f4eedb; --dim: #b3b598; --ink: #07090a;
  --line: #48503a; --red: #c3141b; --orange: #d9802a; --mustard: #e8b84b; --teal: #5fb39c; --green: #a8cc58;
  --paper: #ece2c2; --cloud: #c5d8b0;
  --head: Impact, "Haettenschweiler", "Roboto Condensed", "Avenir Next Condensed", sans-serif-condensed, sans-serif;
  --sans: system-ui, sans-serif; --mono: ui-monospace, "Cascadia Mono", Consolas, Menlo, monospace; }
* { box-sizing: border-box; }
html { scroll-behavior: smooth; }
body { margin: 0; background: var(--bg); color: var(--fg); font: 1rem/1.55 var(--sans); }
a { color: var(--mustard); }
a:focus-visible, summary:focus-visible { outline: 3px solid var(--mustard); outline-offset: 2px; }
h1, h2, h3, .button, nav a, .street, .tag { font-family: var(--head); font-weight: 400; text-transform: uppercase;
  letter-spacing: .04em; }
h2 { font-size: clamp(2rem, 6vw, 2.8rem); line-height: 1.05; margin: 0 0 1rem; text-shadow: 3px 3px 0 var(--ink); }
h3 { font-size: 1.4rem; margin: 1.8rem 0 .4rem; }
small, footer { color: var(--dim); }
.label, th { font: .72rem/1.4 var(--mono); letter-spacing: .14em; text-transform: uppercase; color: var(--dim); }
.wrap { max-width: 66rem; margin: 0 auto; padding: 0 1rem; }
.sr { position: absolute; width: 1px; height: 1px; overflow: hidden; clip-path: inset(50%); white-space: nowrap; }

/* The red stamp with corner brackets. */
.stamp, .eyebrow { display: inline-block; margin: 0 0 .7rem; padding: .15rem .8rem; color: #fff;
  background: var(--red); font-family: var(--head); text-transform: uppercase; letter-spacing: .12em;
  border: 2px solid #fff; outline: 2px solid var(--ink); transform: rotate(-1.5deg); }
.eyebrow { font-size: .9rem; }

.banner { display: block; width: 100%; height: auto; max-height: 70vh; object-fit: cover; object-position: 50% 22%;
  aspect-ratio: 16 / 9; background: #7a5a26; }
header { border-bottom: 4px solid var(--ink); background: var(--bg); }
.title { position: relative; margin-top: -2.2rem; }
h1 { margin: 0; }
h1 .stamp { margin: 0; font-size: clamp(1.7rem, 6vw, 3.6rem); line-height: 1.15; border-width: 3px; padding: .1rem 1.2rem;
  box-shadow: 6px 6px 0 var(--ink); }
.hero { display: grid; grid-template-columns: 1fr 19rem; gap: 2.5rem; align-items: start; padding-top: 1.5rem;
  padding-bottom: 3rem; }
.lead { font-size: 1.15rem; max-width: 34rem; }
.button { display: inline-block; font-size: 1.15rem; text-decoration: none; color: var(--ink); background: var(--mustard);
  border: 3px solid var(--ink); padding: .45rem 1.1rem; margin: 0 .7rem .7rem 0; box-shadow: 5px 5px 0 var(--ink); }
.button.alt { background: var(--teal); }
.button:hover { transform: translate(2px, 2px); box-shadow: 3px 3px 0 var(--ink); }

.phone { width: 100%; max-width: 19rem; justify-self: center; background: #1b1d1f; border: 3px solid var(--ink);
  border-radius: 30px; padding: 1.5rem .8rem .9rem; box-shadow: 10px 10px 0 var(--ink), inset 0 0 0 3px #3b403f;
  transform: rotate(2deg); }
.screen { background: var(--cloud); color: #16230f; border: 3px solid var(--ink); border-radius: 8px;
  padding: .5rem .6rem .7rem; font: .8rem/1.4 var(--mono); }
.screen p { margin: .4rem 0 0; }
.status { display: flex; justify-content: space-between; align-items: center; font-size: .65rem;
  border-bottom: 1px solid #16230f55; padding-bottom: .25rem; }
.batt { width: 1.3rem; height: .55rem; border: 1px solid #16230f;
  background: linear-gradient(90deg, #16230f 35%, transparent 35%); }
.screen .sms { width: fit-content; max-width: 88%; border: 2px solid #16230f; border-radius: 9px;
  padding: .2rem .5rem; overflow-wrap: anywhere; }
.screen .me { margin-left: auto; background: #1f3b33; color: #e4f0cf; }
.keys { display: grid; grid-template-columns: repeat(3, 1fr); gap: .35rem .7rem; padding: .8rem 1rem 0; }
.keys i { height: .8rem; border-radius: 8px; background: #3b403f; box-shadow: 0 2px 0 var(--ink); }

nav { position: sticky; top: 0; z-index: 2; background: var(--ink); border-bottom: 3px solid var(--orange); }
nav ul { display: flex; flex-wrap: wrap; justify-content: center; list-style: none; margin: 0 auto; padding: 0 .3rem; }
nav a { display: block; padding: .55rem .9rem; white-space: nowrap; text-decoration: none; color: var(--fg);
  font-size: 1.05rem; }
nav a:hover { background: var(--red); color: #fff; }

section { padding-top: 3.5rem; scroll-margin-top: 2rem; }
.meters { display: grid; grid-template-columns: 1fr 1fr; gap: 1.2rem; margin-bottom: 1.5rem; }
.meter { background: var(--panel); border: 3px solid var(--ink); box-shadow: 7px 7px 0 var(--ink);
  padding: 1rem 1.2rem 1.2rem; }
.meter p { margin: 0; }
.meter small { display: block; }
.meter .big { font: clamp(3rem, 9vw, 4.6rem)/1.1 var(--head); color: var(--mustard);
  text-shadow: 4px 4px 0 var(--ink); margin-top: .5rem; }
.meter .of { font-family: var(--mono); margin-bottom: .7rem; }
.bar { height: .8rem; background: #0d100c; border: 2px solid var(--ink); overflow: hidden; }
.bar i { display: block; height: 100%;
  background: repeating-linear-gradient(115deg, var(--orange) 0 9px, var(--mustard) 9px 18px); }

.stash { display: grid; grid-template-columns: repeat(auto-fill, minmax(11px, 1fr)); gap: 3px; padding: .8rem;
  background: #0d100c; border: 3px solid var(--ink); box-shadow: 7px 7px 0 var(--ink); }
.stash i, .legend i { display: block; aspect-ratio: 1; border-radius: 2px 2px 4px 4px; border: 1px solid #6d775a; }
.stash i.on, .legend i.on { background: var(--green); border-color: var(--green); }
.stash i { cursor: pointer; touch-action: manipulation;
  -webkit-tap-highlight-color: transparent; }
.stash i:hover, .stash i.sel { transform: scale(1.8); background: var(--mustard); border-color: #fff; }
.stash i:focus-visible { outline: 2px solid #fff; outline-offset: 1px; }
#tag { position: fixed; z-index: 5; width: max-content; max-width: min(19rem, calc(100vw - 16px)); pointer-events: none;
  background: var(--paper); color: #24201a; border: 3px solid var(--ink); box-shadow: 6px 6px 0 #000b;
  padding: .55rem .8rem .7rem; font: .8rem/1.45 var(--mono); }
#tag[hidden] { display: none; }
#tag::after { content: ""; position: absolute; left: calc(var(--at, 50%) - 9px); top: 100%; width: 12px; height: 12px;
  background: var(--paper); border: solid var(--ink); border-width: 0 3px 3px 0;
  transform: translate(0, -5px) rotate(45deg); }
#tag.below::after { top: auto; bottom: 100%; transform: translate(0, 5px) rotate(225deg); }
#tag span { display: block; overflow-wrap: anywhere; }
#tag .no { font-size: .68rem; letter-spacing: .12em; color: #655c45; border-bottom: 2px dashed #8a805f;
  padding-bottom: .2rem; margin-bottom: .35rem; }
#tag .what { font: 1rem/1.3 var(--sans); font-weight: 700; margin-bottom: .25rem; }
#tag .seal { display: inline-block; margin-top: .45rem; padding: 0 .55rem; font: 1rem var(--head); letter-spacing: .1em;
  text-transform: uppercase; color: #2f5d14; border: 3px double currentColor; transform: rotate(-3deg); }
#tag .seal.open { color: var(--red); }
.legend { display: flex; flex-wrap: wrap; gap: .3rem 1.4rem; font: .85rem var(--mono); }
.legend span { display: flex; align-items: center; gap: .5rem; }
.legend i { width: .75rem; }

/* The district map stands in the alley. */
#map { margin-top: 3.5rem; padding-bottom: 3rem; border-block: 4px solid var(--ink);
  background: linear-gradient(#141811e0, #14181199 30%, #141811e6), url(img/alley.jpg) center / cover, var(--bg); }
.map { display: grid; grid-template-columns: repeat(4, 1fr); grid-auto-flow: dense; gap: 14px; list-style: none;
  margin: 0; padding: 0; }
.block { display: flex; flex-direction: column; justify-content: space-between; gap: .7rem; min-width: 0;
  background: #212719ee; border: 3px solid var(--ink); box-shadow: 6px 6px 0 var(--ink); padding: .8rem; }
.block.big-block { grid-column: span 2; }
.block.held { border-color: var(--green); }
.block:hover { border-color: var(--mustard); }
.block a { display: flex; flex-direction: column; text-decoration: none; color: var(--fg); }
.street { font-size: 1.45rem; line-height: 1.1; color: var(--cloud); }
.topic { font-size: .8rem; color: var(--dim); min-height: 2.5em; }
.share { font: 2.2rem var(--head); color: var(--mustard); }
.count { font: .8rem var(--mono); color: var(--dim); }
.files { background: #141811f2; border: 3px solid var(--ink); padding: 0 1rem .5rem; margin-top: 2rem; }

details { border-bottom: 1px solid var(--line); padding: .6rem 0; }
summary { cursor: pointer; font-weight: 700; }
.wide { overflow-x: auto; scroll-margin-top: 7rem; }
table { width: 100%; border-collapse: collapse; }
th, td { padding: .5rem .35rem; border-bottom: 1px solid var(--line); text-align: left; vertical-align: top;
  overflow-wrap: anywhere; }
th { font-weight: 500; vertical-align: bottom; }
tbody tr:last-child td { border-bottom: 0; }
.n { text-align: right; white-space: nowrap; overflow-wrap: normal; font-family: var(--mono); font-size: .9em; }
th.n { white-space: normal; font-size: .72rem; }
th.n:first-child, td.n:first-child { width: 1%; text-align: left; padding-right: 1rem; }
.list { font-size: .85rem; margin-top: .4rem; }
.list .addr { font-family: var(--mono); color: var(--dim); overflow-wrap: normal; }
.list .state { color: var(--green); white-space: nowrap; }
.list .open .state { color: #ff8a70; }

.shelf td { vertical-align: middle; }
.shelf .bar { min-width: 4rem; }
.shelf td:nth-child(2) { width: 35%; }
.tag { display: block; font-size: 1.15rem; color: var(--mustard); }
.tag + small { font-family: var(--mono); white-space: nowrap; }
.crew tbody tr:first-child { background: linear-gradient(90deg, #c3141b55, transparent); }
.crew .tag { font-size: .85rem; letter-spacing: .14em; color: var(--teal); }
.crew td:nth-child(2) a, .crew td:nth-child(2) bdi { font-weight: 700; font-size: 1.1rem; }

.ledger { background: var(--paper); color: #24201a; border: 3px solid var(--ink); box-shadow: 8px 8px 0 var(--ink);
  padding: .8rem 1rem 1rem 2.4rem; font-family: var(--mono);
  background-image: linear-gradient(90deg, transparent 1.4rem, #c3141b88 1.4rem calc(1.4rem + 2px), transparent 0); }
.ledger th, .ledger small { color: #655c45; }
.ledger td, .ledger th { border-bottom-color: #5d7f8c66; }
.ledger a { color: #8f1016; }
.ledger p { margin-bottom: 0; }

.job { margin-top: 3.5rem; background: var(--panel); border: 3px solid var(--ink); box-shadow: 8px 8px 0 var(--red);
  padding: 1.2rem 1.4rem; }
.job h2 { color: var(--mustard); }
.job li { margin: .3rem 0; }
footer { margin-top: 3rem; padding-bottom: 2rem; font-size: .85rem; }

@media (prefers-reduced-motion: reduce) { html { scroll-behavior: auto; } }
@media (max-width: 52rem) {
  .hero { grid-template-columns: 1fr; }
  .phone { transform: none; }
  .map { grid-template-columns: 1fr 1fr; gap: 10px; }
}
@media (pointer: coarse) { .stash { grid-template-columns: repeat(auto-fill, minmax(15px, 1fr)); gap: 4px; } }
@media (max-width: 30rem) {
  body { font-size: .92rem; }
  .title { margin-top: -1rem; }
  nav a { padding: .45rem .4rem; font-size: .85rem; letter-spacing: .02em; }
  .meters { grid-template-columns: 1fr; }
  .block { padding: .6rem; box-shadow: 4px 4px 0 var(--ink); }
  .street { font-size: 1.15rem; }
  th { letter-spacing: .06em; }
  .ledger { padding-left: 1.9rem; padding-right: .6rem;
    background-image: linear-gradient(90deg, transparent 1rem, #c3141b88 1rem calc(1rem + 2px), transparent 0); }
  .list th { letter-spacing: 0; }
  .list .state { white-space: normal; width: 5rem; }
}
</style>
</head>
<body>
<header>
<img class="banner" src="img/hero.jpg" srcset="img/hero-small.jpg 800w, img/hero.jpg 1600w" sizes="100vw"
  width="1600" height="900" alt="Drug Dealer Simulator key art: a hooded dealer slipping past a line of riot police">
<div class="wrap title">
<h1><span class="sr">Drug Dealer Simulator </span><span class="stamp">Decompilation</span></h1>
</div>
<div class="wrap hero">
<div>
<p class="lead">We are turning the game's own C++ code back into readable source, one function at a time. A function
counts when our C++ compiles to exactly the same bytes as the game's. Pure product, no cutting.</p>
<p><a class="button" href="@REPO@">The project on GitHub</a><a class="button alt" href="#job">Take a job</a></p>
</div>
@PHONE@
</div>
</header>
<nav aria-label="Sections"><ul>
<li><a href="#stash">Stash</a></li><li><a href="#sizes">Packages</a></li><li><a href="#map">Map</a></li>
<li><a href="#crew">Crew</a></li><li><a href="#ledger">Ledger</a></li><li><a href="#job">Jobs</a></li>
</ul></nav>
<main>
<section id="stash" class="wrap">
<p class="eyebrow">The stash</p>
<h2>Progress</h2>
<div class="meters">
@PROGRESS@</div>
@STASH@</section>
<section id="sizes" class="wrap">
<p class="eyebrow">Package weights</p>
<h2>By size</h2>
<p>Small functions are usually easier to do first. This shows how many are done in each size group.</p>
@SIZES@</section>
<section id="map">
<div class="wrap">
<p class="eyebrow">Turf taken, district by district</p>
<h2>Progress by topic</h2>
@TOPICS@</div></section>
<section id="crew" class="wrap">
<p class="eyebrow">The crew</p>
<h2>Ranking</h2>
@RANKING@</section>
<section id="ledger" class="wrap">
<p class="eyebrow">The ledger</p>
<h2>Latest solved</h2>
<div class="ledger">
@LATEST@@NOTE@</div></section>
<div class="wrap"><div class="job" id="job">
<h2>How to help</h2>
<ol>
<li>Get your own copy of the game. You need it, and nothing from it is shared here.</li>
<li>Follow <a href="@REPO@#start">the start guide</a>.</li>
<li>Solve a function and send a pull request. Your name goes in the ledger.</li>
</ol>
</div></div>
</main>
<div id="tag" role="tooltip" hidden></div>
<footer class="wrap"><p>Drug Dealer Simulator art and screenshots belong to their owners. Unofficial fan project,
not affiliated with or endorsed by the makers of the game.</p></footer>
<script>@SCRIPT@</script>
</body>
</html>
"""


def page(functions, total, total_bytes, all_sizes, topic_data=None, eq=None):
    eq = eq or {"confirmed": [], "candidates": []}
    equiv_note = (f'<p class="equiv"><b>{len(eq["confirmed"]):,}</b> confirmed equivalent '
                  f'(not counted in matched or the percentage)'
                  + (f'; {len(eq["candidates"]):,} candidate' if eq["candidates"] else "")
                  + '</p>\n')
    progress = (meter("Functions", "Packages bagged", len(functions), total)
                + meter("Bytes", "Weight on the scale", sum(f["size"] for f in functions), total_bytes)
                + equiv_note)
    sizes = table([("Size in bytes", ""), ("Filled", ""), ("Solved", NUMBER), ("%", NUMBER)],
                  [(f'<span class="tag">{PACKAGES[label]}</span><small>{label} B</small>',
                    bar(label, done, n, f"{label} bytes: functions"), f"{done:,} of {n:,}", f"{done / n:.1%}")
                   for label, done, n in size_rows(functions, all_sizes)],
                  "No functions yet.", ' class="shelf"')
    ranks = table([("Rank", NUMBER), ("Name", ""), ("Functions", NUMBER), ("Bytes", NUMBER)],
                  [(rank, f'<span class="tag">{TITLES[rank - 1] if rank <= len(TITLES) else "Runner"}</span>'
                          f"{who(shown, user)}", f"{count:,}", f"{size:,}")
                   for rank, shown, user, count, size in ranking(functions)],
                  "Nothing solved yet.", ' class="crew"')
    latest = sorted(functions, key=lambda f: (-f["order"], f["address"]))[:10]
    latest = table([("Function, who and date", ""), ("Bytes", NUMBER)],
                   [(html.escape(f["name"] or "0x" + f["address"])
                     + (" <small>(example)</small>" if f["address"] in EXAMPLES else "")
                     + f"<br><small>{who(*f['who'][1:])} on {f['date']}</small>",
                     f"{f['size']:,}") for f in latest], "Nothing solved yet.")
    examples = sum(f["address"] in EXAMPLES for f in functions)
    note = (f"<p><small>{examples} of the solved functions are the project's own examples. They count for their "
            "author like any other.</small></p>\n" if examples else "")
    digest = base64.b64encode(hashlib.sha256(SCRIPT.encode("utf-8")).digest()).decode("ascii")
    out = PAGE.replace("@REPO@", REPO)
    # One pass, so that a name holding a placeholder stays as it is.
    parts = {"@PHONE@": phone(functions, total, total_bytes), "@PROGRESS@": progress,
             "@STASH@": stash(topic_data or {}, functions), "@SIZES@": sizes, "@TOPICS@": topic_section(topic_data or {}),
             "@RANKING@": ranks, "@SCRIPT@": SCRIPT, "@HASH@": digest, "@LATEST@": latest, "@NOTE@": note}
    return re.sub("|".join(parts), lambda m: parts[m[0]], out)


def build(root, folder):
    functions, total, total_bytes, all_sizes = solved(root)
    eq = equivalents(root, {f["address"] for f in functions})
    topic_data = topics(root, {f["address"] for f in functions})
    names = {e["address"][2:].lower(): e["name"] for entries in topic_data.values() for e in entries}
    for f in functions:
        f["name"] = f["name"] or names.get(f["address"].lower(), "")
    out = Path(folder) / "index.html"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(page(functions, total, total_bytes, all_sizes, topic_data, eq), "utf-8", newline="\n")
    shutil.copytree(PICTURES, out.parent / "img", ignore=shutil.ignore_patterns("*.md"), dirs_exist_ok=True)
    return out, len(functions), total


def main():
    ap = argparse.ArgumentParser(description="Build the leaderboard page.")
    ap.add_argument("folder", help="where to write index.html")
    out, done, total = build(ROOT, ap.parse_args().folder)
    print(f"wrote {out.name}: {done} of {total} functions solved")


if __name__ == "__main__":
    main()
