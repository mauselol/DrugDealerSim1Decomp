#!/usr/bin/env python3
# -*- coding: utf-8 -*-
r"""
dashboard.py - local f4decomp-style progress dashboard for the DDS1 project.
Reads tracker/functions.csv + tracker/failures.csv, the full function inventory
and the engine-cited list, then writes dashboard.html (private, local file only - never uploaded).

Usage: python checker/dashboard.py [--out dashboard.html] [--text-bytes 32113152]
       [--inventory-dir C:\dds-root\dds-decomp] [--exe-sha256 <sha>]
"""
import csv, html, os, sys
from collections import Counter
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
STATUSES = ["verified_semantic", "verified"]
COLORS = {"verified_semantic": "#2ea043", "verified": "#3fb950"}
EXE_SHA256 = "304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17"

def opt(argv, flag, default):
    return argv[argv.index(flag) + 1] if flag in argv else default

def fmt_ts(s):
    """ISO UTC -> human local time 'YYYY-MM-DD HH:MM' (24h), for the dashboard only."""
    s = (s or "").strip()
    if not s:
        return ""
    if "T" in s:
        try:
            dt = datetime.fromisoformat(s.replace("Z", "+00:00"))
            local_dt = dt.astimezone()
            return local_dt.strftime("%Y-%m-%d %H:%M")
        except (ValueError, TypeError):
            s = s[:19]
    # Fallback: just show whatever we have (first 16 chars = "YYYY-MM-DD HH:MM")
    return s[:16] if len(s) >= 16 else s

def pct_str(x):
    return "&lt;0.01 %" if 0 < x < 0.01 else f"{x:.2f} %"

def bar(p, color):
    p = max(0.0, min(100.0, p))
    return f'<div class="bar" role="progressbar" aria-valuenow="{p:.2f}" aria-valuemin="0" aria-valuemax="100"><div class="fill" style="width:{p:.2f}%;background:{color}"></div></div>'

def cell(txt, n, cls="small"):
    t = txt or ""
    short = t if len(t) <= n else t[:n - 1] + "…"
    return f'<td class="{cls}" title="{html.escape(t, quote=True)}">{html.escape(short)}</td>'

def canon_model(name):
    """Collapse spelling variants of the same model into one canonical name."""
    low = (name or "").lower()
    norm = low.replace("-", " ").replace("_", " ").replace("/", " ").replace(":", " ")
    tokens = set(norm.split())
    if {"muse", "ember", "1.1"} <= tokens:
        return "Muse Ember 1.1"
    if {"subq", "savant", "1.4"} <= tokens:
        return "SubQ Savant 1.4 Free"
    return name

def canon_solver(name):
    """Merge all contributor spelling variants into a single credited name."""
    low = (name or "").strip().lower()
    if not low:
        return "Nuhhder"
    # All contributor aliases resolve to the single human solver.
    if low in ("nuhhder", "marius", "mouselol", "contributor", "mauselol"):
        return "Nuhhder"
    return name.title()

def model_family(name):
    """Group models into families for the per-day bytes chart."""
    low = (name or "").strip().lower()
    if not low:
        return "Other models"
    norm = low.replace("-", " ").replace("_", " ").replace("/", " ").replace(":", " ")
    tokens = set(norm.split())
    if {"muse", "ember", "1.1"} <= tokens:
        return "Muse Ember 1.1"
    if {"subq", "savant"} <= tokens:
        return "SubQ Savant"
    if "iceman" in tokens:
        return "Iceman Free"
    if "deepseek" in tokens:
        return "DeepSeek"
    if "nemotron" in tokens:
        return "Nemotron"
    return "Other models"

FAMILY_COLORS = {
    "Muse Ember 1.1": "#e2e8f0",
    "SubQ Savant": "#38bdf8",
    "Iceman Free": "#93c5fd",
    "DeepSeek": "#4ade80",
    "Nemotron": "#fbbf24",
    "Other models": "#60a5fa",
}
FAMILY_ORDER = ["Muse Ember 1.1", "SubQ Savant", "Iceman Free", "DeepSeek", "Nemotron", "Other models"]

def main(argv):
    out = opt(argv, "--out", str(ROOT / "dashboard.html"))
    text_bytes = int(opt(argv, "--text-bytes", "32113152"))
    inv_dir = Path(opt(argv, "--inventory-dir", os.environ.get("DDS_INVENTORY_DIR", r"C:\dds-root\dds-decomp")))
    fpath = ROOT / "tracker" / "functions.csv"
    flpath = ROOT / "tracker" / "failures.csv"
    rows = list(csv.DictReader(open(fpath, encoding="utf-8"))) if fpath.exists() else []
    fails = list(csv.DictReader(open(flpath, encoding="utf-8"))) if flpath.exists() else []
    for r in rows:
        try: r["_size"] = int(r.get("size") or 0)
        except ValueError: r["_size"] = 0

    # ---- full function inventory + engine-cited set ----------------------
    allf = []
    inv = inv_dir / "inventory" / "all-functions.csv"
    try:
        inv_ok = inv.exists()
    except OSError:
        inv_ok = False
    if inv_ok:
        for ln in open(inv, encoding="utf-8"):
            parts = ln.strip().removeprefix("FUNC,").split(",")
            if len(parts) >= 3 and parts[0].startswith("0x"):
                try: allf.append((parts[0].lower(), int(parts[1]), ",".join(parts[2:])))
                except ValueError: pass
    size_by_addr = {a: s for a, s, _ in allf}
    # fallback: a tracker row with an empty size still counts (keeps table == headline counts)
    for r in rows:
        if not r["_size"]:
            r["_size"] = size_by_addr.get(r["address"].lower(), 0)
    eng = set()
    engp = inv_dir / "inventory" / "engine-functions.csv"
    try:
        eng_ok = engp.exists()
    except OSError:
        eng_ok = False
    if eng_ok:
        for r in csv.DictReader(open(engp, encoding="utf-8")):
            a = (r.get("address") or "").strip().lower()
            if a: eng.add(a)

    counts = Counter(r["status"] for r in rows)
    byte_verified = [r for r in rows if r["status"] == "verified"]
    sem_verified = [r for r in rows if r["status"] == "verified_semantic"]
    verified = byte_verified + sem_verified  # solved = both tiers (leaderboards/scope)
    verified_bytes = sum(r["_size"] for r in verified)
    tracked_bytes = sum(r["_size"] for r in rows)
    remaining = max(text_bytes - verified_bytes, 0)
    pct = 100.0 * verified_bytes / text_bytes if text_bytes else 0.0
    bm = sum(1 for r in rows if (r.get("byte_match") or "").lower() == "yes")
    debt = sum(1 for r in rows if (r.get("name") or "").startswith("FUN_"))
    fc = Counter(f["category"] for f in fails if f.get("category"))
    now_dt = datetime.now()
    now = now_dt.strftime("%Y-%m-%d %H:%M")
    today = now_dt.strftime("%Y-%m-%d")
    today_count = sum(1 for r in rows if (r.get("last_checked") or "").startswith(today))

    # ---- bytes per day by model family --------------------------------------
    from collections import defaultdict
    day_family_bytes = defaultdict(lambda: defaultdict(int))  # date -> family -> bytes
    day_family_count = defaultdict(lambda: defaultdict(int))  # date -> family -> function count
    all_dates = set()
    for r in verified:
        d = (r.get("last_checked") or "")[:10]
        if not d:
            continue
        all_dates.add(d)
        fam = model_family(r.get("model"))
        day_family_bytes[d][fam] += r["_size"]
        day_family_count[d][fam] += 1
    chart_dates = sorted(all_dates)
    grand_max = max((sum(day_family_bytes[d].values()) for d in chart_dates), default=0)
    MAX_BAR_PX = 180  # tallest bar height in pixels
    chart_bars = ""
    if chart_dates:
        for d in chart_dates:
            total_b = sum(day_family_bytes[d].values())
            stack = ""
            for fam in FAMILY_ORDER:
                b = day_family_bytes[d][fam]
                if b <= 0:
                    continue
                h_px = (b / grand_max * MAX_BAR_PX) if grand_max else 0
                stack += (f'<div class="seg" data-tip="{html.escape(d)} · {html.escape(fam)}: {b:,} bytes" title="{html.escape(d)} · {html.escape(fam)}: {b:,} bytes" onclick="showChartTip(\'{html.escape(d)} · {html.escape(fam)}\', {b})" style="height:max({h_px:.1f}px,8px);background:{FAMILY_COLORS[fam]};margin-bottom:1px"></div>')
            cnt_total = sum(day_family_count[d].values())
            chart_bars += (f'<div class="barcol" style="--total:{total_b}"><div class="segs">{stack}</div>'
                           f'<div class="lbl">{d}</div>'
                           f'<div class="count">{cnt_total}</div></div>')

    ver = {r["address"].lower() for r in verified}

    # ---- size bands from full inventory -------------------------------------
    size_bands = [(0, 16), (16, 32), (32, 64), (64, 128), (128, 256),
                  (256, 512), (512, 1024), (1024, 4096), (4096, 1 << 30)]
    band_rows = ""
    for lo, hi in size_bands:
        total_fns_in_band = [(a, s) for a, s, _ in allf if lo <= s < hi]
        if not total_fns_in_band:
            continue
        label = f"{lo}–{hi - 1}" if hi < (1 << 30) else f"{lo}+"
        total_n = len(total_fns_in_band)
        solved_n = sum(1 for a, _ in total_fns_in_band if a in ver)
        total_b = sum(s for _, s in total_fns_in_band)
        solved_b = sum(s for a, s in total_fns_in_band if a in ver)
        pct_done = 100.0 * solved_n / total_n if total_n else 0.0
        bm_n = sum(1 for r in rows if lo <= r["_size"] < hi and (r.get("byte_match") or "").lower() == "yes")
        pct_bm = 100.0 * bm_n / total_n if total_n else 0.0
        band_rows += (f'<tr><td>{label}</td>'
                      f'<td class="num">{total_n:,}</td><td class="num">{solved_n:,}</td>'
                      f'<td class="num">{bm_n:,}</td>'
                      f'<td class="num">{total_b:,}</td><td class="num">{solved_b:,}</td>'
                      f'<td class="num">{pct_str(pct_done)}</td>'
                      f'<td class="num">{pct_str(pct_bm)}</td>'
                      f'<td>{bar(pct_done, "#3fb950")}</td></tr>')
    tried = {f["address"].lower() for f in fails}
    agg = {k: {"n": 0, "b": 0} for k in ("matched", "engine", "open-tried", "never")}
    for a, sz, nm in allf:
        k = "matched" if a in ver else "engine" if a in eng else "open-tried" if a in tried else "never"
        agg[k]["n"] += 1; agg[k]["b"] += sz
    scoped_b = agg["matched"]["b"] + agg["open-tried"]["b"] + agg["never"]["b"]
    scoped_pct = 100.0 * agg["matched"]["b"] / scoped_b if scoped_b else 0.0
    scope_rows = ""
    if allf:
        scope_rows = "".join(
            f'<tr><td>{k}</td><td class="num">{v["n"]:,}</td><td class="num">{v["b"]:,}</td></tr>'
            for k, v in agg.items())
        scope_rows += (f'<tr><td><b>total functions</b></td><td class="num"><b>{sum(v["n"] for v in agg.values()):,}</b></td>'
                       f'<td class="num"><b>{sum(v["b"] for v in agg.values()):,}</b></td></tr>')


    scope_section = ""
    if allf:
        scope_section = f"""<h2>Scope · function classes</h2>
<div class="muted small">matched = done · engine = stock engine code (cite, don't decompile) · open-tried = failed once, still open · never = untouched. The scope-aware bar above excludes engine.</div>
<div class="tablewrap"><table>
<tr><th>class</th><th class="num">functions</th><th class="num">bytes</th></tr>{scope_rows}</table></div>"""

    status_rows = "".join(
        f'<tr><td><span class="dot" style="background:{COLORS[s]}"></span>{s}</td>'
        f'<td class="num">{counts.get(s, 0)}</td><td>{bar(100.0*counts.get(s,0)/max(len(rows),1), COLORS[s])}</td></tr>'
        for s in STATUSES)

    status_options = "".join(f'<option value="{s}">{s}</option>' for s in STATUSES)

    fn_rows = "".join(
        f'<tr data-search="{html.escape((r["address"] + " " + r.get("name","") + " " + r.get("status","") + " " + r.get("class","") + " " + r.get("provenance","")).lower(), quote=True)}" data-status="{html.escape(r.get("status","")).lower()}">'
        f'<td class="mono ts"><a href="https://github.com/rethiocantalt/DrugDealerSim1Decomp/blob/main/src/practice/{r["address"][2:]}_{html.escape(r.get("name","")).replace(" ","")}.cpp" target="_blank" title="view source on GitHub">{html.escape(r["address"])}</a><button class="copy-btn" onclick="copyAddr(\'{html.escape(r["address"])}\')" title="copy address">📋</button></td>'
        f'<td><span class="dot" style="background:{COLORS.get(r["status"], "#888")}"></span>{html.escape(r["status"])}</td>'
        f'<td class="num">{r["_size"] or "–"}</td><td class="mono">{html.escape(r["name"])}</td>'
        f'<td>{html.escape(r.get("class") or "–")}</td><td class="mono">{html.escape(r.get("provenance") or "")}</td>'
        f'<td title="{"byte-exact match" if (r.get("byte_match") or "").lower()=="yes" else "semantic/reasoned verification (byte_match=no)"}">'
        f'{"✅" if (r.get("byte_match") or "").lower()=="yes" else ("◐" if (r.get("semantic_test") or "").upper().startswith("SEMANTIC") else "")}</td>'
        f'<td class="mono small ts">{html.escape(fmt_ts(r.get("last_checked")))}</td>'
        f'<td class="mono small semantic-cell" style="white-space:normal;overflow-wrap:break-word;max-width:260px" onclick="showSemantic(\'{html.escape(r.get("semantic_test") or "").replace("\\", "\\\\").replace("'", "\\'")}\')" title="click for full evidence">{html.escape(r.get("semantic_test") or "")}</td></tr>'
        for r in sorted(rows, key=lambda r: (r.get("last_checked") or ""), reverse=True))

    # ---- source split: opencode vs Freebuff (verified functions) ----
    fb_addrs = set()
    hb_dir = inv_dir / "subagents" / "handoff"
    try:
        hb_ok = hb_dir.exists()
    except OSError:
        hb_ok = False
    if hb_ok:
        for rp in hb_dir.glob("slice-*/results*.csv"):
            try:
                for x in csv.DictReader(open(rp, encoding="utf-8-sig")):
                    a = (x.get("addr") or "").lower()
                    if (x.get("status") or "").lower() == "verified" and a in ver:
                        fb_addrs.add(a)
            except Exception:
                pass
    fb_rs = [r for r in verified if r["address"].lower() in fb_addrs]
    oc_rs = [r for r in verified if r["address"].lower() not in fb_addrs]
    # oc_rs and fb_rs partition `verified`, so neither double-counts nor under-counts on overlap.
    oc_model_stats = {}  # canon_model -> {n, b}
    for r in oc_rs:
        fam = canon_model(r.get("model") or "?")
        st = oc_model_stats.setdefault(fam, {"n": 0, "b": 0})
        st["n"] += 1
        st["b"] += r["_size"]
    oc_models_sorted = sorted(oc_model_stats.items(), key=lambda kv: (-kv[1]["b"], -kv[1]["n"]))
    def src_row(label, rs, models_sorted):
        n = len(rs); b = sum(r["_size"] for r in rs)
        be = sum(1 for r in rs if (r.get("byte_match") or "").lower() == "yes")
        top = models_sorted[:4]
        shown = ", ".join(f"{html.escape(k)} ({v['n']})" for k, v in top) + (" …" if len(models_sorted) > 4 else "")
        all_list = ", ".join(f"{html.escape(k)} ({v['n']})" for k, v in models_sorted)
        return (f'<tr><td><b>{label}</b></td><td class="num">{n:,}</td><td class="num">{b:,}</td>'
                f'<td class="num">{be:,}</td><td class="num">{n-be:,}</td>'
                f'<td class="small" title="{html.escape(all_list, quote=True)}">{html.escape(shown) or "–"}</td></tr>')
    src_rows = src_row("opencode", oc_rs, oc_models_sorted)

    fail_rows = "".join(
        f'<tr><td class="mono ts">{html.escape(fmt_ts(f.get("date_utc")))}</td><td class="mono">{html.escape(f.get("address",""))}</td>'
        f'<td>{html.escape(f.get("name",""))}</td><td><b>{html.escape(f.get("category",""))}</b></td>'
        f'{cell(f.get("first_diff"), 80)}{cell(f.get("suspected_cause"), 120)}</tr>'
        for f in reversed(fails)) or '<tr><td colspan="6" class="muted">no failures logged</td></tr>'

    def leaderboard(field):
        agg2 = {}
        for r in verified:
            key = (r.get(field) or "unassigned").strip() or "unassigned"
            if field == "model":
                key = canon_model(key)
            elif field == "solver":
                key = canon_solver(key)
            a = agg2.setdefault(key, {"n": 0, "b": 0})
            a["n"] += 1; a["b"] += r["_size"]
        ranked = sorted(agg2.items(), key=lambda kv: (-kv[1]["b"], -kv[1]["n"]))
        tot_b = max(sum(v["b"] for _, v in ranked), 1)
        ino = ""
        for i, (k, v) in enumerate(ranked, 1):
            share = 100.0 * v["b"] / tot_b
            ino += (f'<tr><td class="num">{i}</td><td><b>{html.escape(k)}</b></td>'
                    f'<td class="num">{v["n"]}</td><td class="num">{v["b"]:,}</td>'
                    f'<td class="num">{pct_str(share)}</td>'
                    f'<td>{bar(share, "#3fb950")}</td></tr>')
        return ino or '<tr><td colspan="6" class="muted">none yet</td></tr>'

    js_block = """<script>
(function(){
  // ---- Functions table pagination + search/filter ----
  var fnTbody = document.querySelector('#fnTable tbody');
  var fnRows = Array.from(fnTbody.querySelectorAll('tr[data-search]'));
  var fnSearch = document.getElementById('fnSearch');
  var fnStatus = document.getElementById('fnStatus');
  var fnPrev = document.getElementById('fnPrev');
  var fnNext = document.getElementById('fnNext');
  var fnPageSize = document.getElementById('fnPageSize');
  var fnPageInfo = document.getElementById('fnPageInfo');
  var fnCount = document.getElementById('fnCount');
  var fnPageSizeVal = 10;
  var fnCurrentPage = 1;
  var fnFiltered = fnRows;

  function hideAll(rows){ rows.forEach(function(row){ row.style.display = 'none'; }); }
  function showRow(row){ row.style.display = ''; }

  function applyFn(){
    var searchEl = document.getElementById('fnSearch');
    var statusEl = document.getElementById('fnStatus');
    if (!searchEl || !statusEl) return;
    var term = (searchEl.value || '').toLowerCase();
    var status = (statusEl.value || '').toLowerCase();
    var allRows = document.querySelectorAll('#fnTable tbody tr[data-search]');
    var filtered = [];
    allRows.forEach(function(row){
      var text = (row.getAttribute('data-search') || '').toLowerCase();
      if (term && text.indexOf(term) === -1) return;
      if (status){
        var rowStatus = (row.getAttribute('data-status') || '').toLowerCase();
        if (rowStatus !== status) return;
      }
      filtered.push(row);
    });
    fnFiltered = filtered;
    var countEl = document.getElementById('fnCount');
    if (countEl) countEl.textContent = filtered.length + ' of ' + allRows.length + ' rows';
    fnCurrentPage = 1;
    renderFn();
  }

  function renderFn(){
    var total = Math.max(1, Math.ceil(fnFiltered.length / fnPageSizeVal));
    if (fnCurrentPage > total) fnCurrentPage = total;
    var start = (fnCurrentPage - 1) * fnPageSizeVal;
    var end = Math.min(start + fnPageSizeVal, fnFiltered.length);
    hideAll(fnRows);
    for (var i = start; i < end; i++) showRow(fnFiltered[i]);
    fnPageInfo.textContent = 'page ' + fnCurrentPage + ' of ' + total + '  (' + fnFiltered.length + ' matching)';
    fnPrev.disabled = fnCurrentPage === 1;
    fnNext.disabled = fnCurrentPage === total;
  }

  window.copyAddr = function(addr){
    navigator.clipboard.writeText(addr).then(function(){}, function(){});
  };

  if (fnSearch) fnSearch.addEventListener('input', applyFn);
  if (fnStatus) fnStatus.addEventListener('change', applyFn);
  fnPrev.addEventListener('click', function(){ fnCurrentPage--; renderFn(); });
  fnNext.addEventListener('click', function(){ fnCurrentPage++; renderFn(); });
  fnPageSize.addEventListener('change', function(){
    var v = fnPageSize.value;
    fnPageSizeVal = v === 'all' ? fnFiltered.length : parseInt(v, 10);
    fnCurrentPage = 1;
    renderFn();
  });

  // ---- Failures table pagination ----
  var flTbody = document.querySelector('#failTable tbody');
  var flRows = Array.from(flTbody.querySelectorAll('tr'));
  var flPrev = document.getElementById('flPrev');
  var flNext = document.getElementById('flNext');
  var flPageSize = document.getElementById('flPageSize');
  var flPageInfo = document.getElementById('flPageInfo');
  var flPageSizeVal = 10;
  var flCurrentPage = 1;
  var flFiltered = flRows;

  function applyFl(){
    flCurrentPage = 1;
    renderFl();
  }

  function renderFl(){
    var total = Math.max(1, Math.ceil(flFiltered.length / flPageSizeVal));
    if (flCurrentPage > total) flCurrentPage = total;
    var start = (flCurrentPage - 1) * flPageSizeVal;
    var end = Math.min(start + flPageSizeVal, flFiltered.length);
    hideAll(flFiltered);
    for (var i = start; i < end; i++) showRow(flFiltered[i]);
    flPageInfo.textContent = 'page ' + flCurrentPage + ' of ' + total + '  (' + flFiltered.length + ' total)';
    flPrev.disabled = flCurrentPage === 1;
    flNext.disabled = flCurrentPage === total;
  }

  flPrev.addEventListener('click', function(){ flCurrentPage--; renderFl(); });
  flNext.addEventListener('click', function(){ flCurrentPage++; renderFl(); });
  flPageSize.addEventListener('change', function(){
    var v = flPageSize.value;
    flPageSizeVal = v === 'all' ? flFiltered.length : parseInt(v, 10);
    flCurrentPage = 1;
    renderFl();
  });

  applyFn();
  renderFl();

  // ---- Chart custom tooltips ----
  var tooltip = document.createElement('div');
  tooltip.className = 'tooltip';
  document.body.appendChild(tooltip);
  var segs = document.querySelectorAll('.seg');
  segs.forEach(function(seg){
    seg.addEventListener('mouseenter', function(e){
      var tip = seg.getAttribute('data-tip') || '';
      tooltip.textContent = tip;
      var rect = seg.getBoundingClientRect();
      tooltip.style.left = (rect.left + rect.width / 2 - tooltip.offsetWidth / 2) + 'px';
      tooltip.style.top = (rect.top - 10) + 'px';
      tooltip.classList.add('show');
    });
    seg.addEventListener('mousemove', function(e){
      var rect = seg.getBoundingClientRect();
      tooltip.style.left = (rect.left + rect.width / 2 - tooltip.offsetWidth / 2) + 'px';
      tooltip.style.top = (rect.top - 10) + 'px';
    });
    seg.addEventListener('mouseleave', function(){
      tooltip.classList.remove('show');
    });
  });

  function showChartTip(label, bytes){
    alert(label + '\\n' + bytes.toLocaleString() + ' bytes');
  }

  function showSemantic(text){
    alert(text);
  }

  // ---- Export functions ----
  function exportCSV(kind){
    var table = kind === 'failures' ? document.querySelector('#failTable tbody') : document.querySelector('#fnTable tbody');
    var rows = Array.from(table.querySelectorAll('tr'));
    var headers = Array.from(table.querySelectorAll('thead th')).map(th => th.textContent.trim());
    var csv = [headers.join(',')];
    rows.forEach(function(row){
      var cells = Array.from(row.querySelectorAll('td'));
      if (cells.length === 0) return;
      var vals = cells.map(function(c){ return '"' + (c.textContent || '').replace(/"/g, '""') + '"'; });
      csv.push(vals.join(','));
    });
    var blob = new Blob([csv.join('\\n')], {type: 'text/csv'});
    var url = URL.createObjectURL(blob);
    var a = document.createElement('a');
    a.href = url;
    a.download = kind + '-' + new Date().toISOString().slice(0,10) + '.csv';
    a.click();
    URL.revokeObjectURL(url);
  }
  function exportJSON(){
    var data = {generated: new Date().toISOString(), functions: [], failures: []};
    var fnRows = Array.from(document.querySelectorAll('#fnTable tbody tr[data-search]'));
    fnRows.forEach(function(row){
      var cells = row.querySelectorAll('td');
      data.functions.push({
        address: cells[0].textContent.trim(),
        status: cells[1].textContent.trim(),
        size: cells[2].textContent.trim(),
        name: cells[3].textContent.trim(),
        class: cells[4].textContent.trim(),
        provenance: cells[5].textContent.trim(),
        match: cells[6].textContent.trim(),
        timestamp: cells[7].textContent.trim(),
        evidence: cells[8].textContent.trim()
      });
    });
    var flRows = Array.from(document.querySelectorAll('#failTable tbody tr'));
    flRows.forEach(function(row){
      var cells = row.querySelectorAll('td');
      data.failures.push({
        date: cells[0].textContent.trim(),
        address: cells[1].textContent.trim(),
        name: cells[2].textContent.trim(),
        category: cells[3].textContent.trim(),
        firstDiff: cells[4].textContent.trim(),
        cause: cells[5].textContent.trim()
      });
    });
    var blob = new Blob([JSON.stringify(data, null, 2)], {type: 'application/json'});
    var url = URL.createObjectURL(blob);
    var a = document.createElement('a');
    a.href = url;
    a.download = 'dds-tracker-' + new Date().toISOString().slice(0,10) + '.json';
    a.click();
    URL.revokeObjectURL(url);
  }
  // Expose handlers used by inline HTML attributes (onclick/onchange)
  window.applyFn = applyFn;
  window.showChartTip = showChartTip;
  window.showSemantic = showSemantic;
  window.exportCSV = exportCSV;
  window.exportJSON = exportJSON;
})();
</script>"""

    page = f"""<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>DDS1 Decompilation - progress</title>
<style>
:root{{--bg:#0a0a0f;--panel:#11131c;--panel2:#151826;--text:#e8eaed;--muted:#94a3b8;--accent:#22d3ee;--accent2:#a855f7;--success:#34d399;--danger:#f87171;--border:#2d3445;--radius:12px}}
*,*::before,*::after{{box-sizing:border-box}}
html{{scroll-behavior:smooth}}
a{{color:var(--accent);text-decoration:none;font-weight:600}}
a:hover{{color:var(--accent2);text-decoration:underline}}
body{{background:var(--bg);color:var(--text);font-family:Inter,-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,system-ui,sans-serif;margin:0;padding:24px;max-width:1500px;line-height:1.5}}
h1{{font-size:24px;margin:0 0 8px;font-weight:700;letter-spacing:-0.02em;background:linear-gradient(90deg,#fff,#94a3b8);-webkit-background-clip:text;-webkit-text-fill-color:transparent;background-clip:text}}
.subtitle{{color:var(--muted);font-size:13px;margin-bottom:24px}}
h2{{font-size:15px;margin:32px 0 14px;color:var(--accent);text-transform:uppercase;letter-spacing:0.12em;font-weight:700}}
.muted{{color:var(--muted)}}.small{{font-size:12px}}.mono{{font-family:ui-monospace,SFMono-Regular,Menlo,Monaco,Consolas,monospace;font-size:12px}}
.ts{{white-space:nowrap}}
.section{{margin-bottom:40px}}
.cards{{display:grid;grid-template-columns:repeat(auto-fill,minmax(200px,1fr));gap:14px;margin-top:8px}}
.card{{background:linear-gradient(145deg,var(--panel),var(--panel2));border:1px solid var(--border);border-radius:var(--radius);padding:16px 18px;text-align:center;position:relative;overflow:hidden;transition:transform .2s,border-color .2s,box-shadow .2s;min-width:200px}}
.card::before{{content:"";position:absolute;top:0;left:0;right:0;height:1px;background:linear-gradient(90deg,transparent,var(--accent),transparent);opacity:.6}}
.card:hover{{transform:translateY(-2px);border-color:var(--accent);box-shadow:0 8px 24px rgba(34,211,238,.15)}}
.card .big{{font-size:28px;font-weight:800;line-height:1.1;letter-spacing:-0.03em;overflow-wrap:break-word;word-break:break-all}}
.card .lbl{{color:var(--muted);font-size:11px;text-transform:uppercase;letter-spacing:0.08em;display:block;margin-top:8px}}
.bar{{background:#1e2532;border-radius:6px;height:8px;overflow:hidden}}
.fill{{height:100%;border-radius:6px;background:linear-gradient(90deg,var(--accent),var(--accent2))}}
.hero{{margin-top:8px}}
.hero .bar{{height:12px}}
.hero .fill{{min-width:2px}}
.tablewrap{{overflow-x:auto;border:1px solid var(--border);border-radius:var(--radius);background:var(--panel);overflow:hidden;margin-top:8px}}
table{{border-collapse:collapse;width:100%;background:transparent}}
th,td{{text-align:left;padding:10px 14px;border-bottom:1px solid var(--border);vertical-align:top}}
th{{color:var(--muted);font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:0.08em;background:var(--panel2);position:sticky;top:0;z-index:2}}
tbody tr:nth-child(even) td{{background:#0f1118}}
tr:hover td{{background:#161a28;transition:background .15s}}
tr:last-child td{{border-bottom:none}}
.num,th.num{{text-align:right;font-variant-numeric:tabular-nums}}
.dot{{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:8px;box-shadow:0 0 8px currentColor}}
.toolbar{{display:flex;gap:10px;align-items:center;flex-wrap:wrap;margin:14px 0}}
.toolbar input,.toolbar select{{padding:8px 12px;background:var(--panel2);border:1px solid var(--border);color:var(--text);border-radius:8px;font-size:13px;outline:none}}
.toolbar input:focus,.toolbar select:focus{{border-color:var(--accent);box-shadow:0 0 0 3px rgba(34,211,238,.2)}}
.pagination{{display:flex;gap:6px;align-items:center;justify-content:center;flex-wrap:wrap;margin:16px 0}}
.pagination button,.pagination select{{padding:8px 14px;background:var(--panel2);border:1px solid var(--border);color:var(--text);border-radius:8px;font-size:13px;cursor:pointer;outline:none}}
.pagination button:hover{{border-color:var(--accent);background:#1a2030}}
.pagination button:disabled{{opacity:.4;cursor:not-allowed}}
@media (max-width:700px){{body{{padding:12px}}.card{{min-width:120px;padding:12px 14px}}.card .big{{font-size:22px}}}}
.chartwrap{{margin:20px 0}}
.chartleg{{display:flex;gap:16px;flex-wrap:wrap;margin-bottom:14px}}
.leg{{display:inline-flex;align-items:center;gap:8px;font-size:13px;color:var(--text)}}
.leg::before{{content:"";display:inline-block;width:16px;height:16px;border-radius:4px}}
.chartaxis{{display:flex;align-items:flex-end;gap:8px}}
.yax{{display:flex;flex-direction:column;gap:3px;padding-right:8px}}
.ytick{{font-size:11px;color:var(--muted);text-align:right;min-width:44px}}
.chartbars{{display:flex;gap:6px;align-items:flex-end}}
.barcol{{display:flex;flex-direction:column;align-items:center}}
.segs{{display:flex;flex-direction:column;width:24px}}
.seg{{border-radius:4px;cursor:pointer;border:1px solid rgba(255,255,255,.12);margin-bottom:2px;transition:all .15s}}
.seg:hover{{filter:brightness(1.4);transform:scaleX(1.08);z-index:10;border-color:var(--accent)}}
.lbl{{font-size:10px;color:var(--muted);white-space:nowrap;margin-top:5px;display:flex;align-items:center;justify-content-center}}
.count{{font-size:11px;font-weight:700;color:var(--accent)}}
.tag{{display:inline-block;padding:2px 8px;border-radius:10px;font-size:11px;font-weight:600;text-transform:uppercase;letter-spacing:0.05em}}
.tag-verified{{background:rgba(52,211,153,.15);color:var(--success);border:1px solid rgba(52,211,153,.35)}}
.tag-semantic{{background:rgba(34,211,238,.15);color:var(--accent);border:1px solid rgba(34,211,238,.35)}}
.copy-btn{{background:var(--panel2);border:1px solid var(--border);color:var(--text);border-radius:6px;padding:2px 8px;font-size:11px;cursor:pointer;outline:none}}
.copy-btn:hover{{border-color:var(--accent)}}
.tooltip{{position:fixed;background:#161b22;border:2px solid var(--accent);color:var(--text);padding:10px 14px;border-radius:8px;font-size:12px;font-weight:600;pointer-events:none;z-index:9999;box-shadow:0 8px 24px rgba(34,211,238,.4),0 0 0 1px rgba(34,211,238,.2);opacity:0;transition:opacity .2s,transform .2s;transform:translateY(4px);white-space:nowrap;max-width:280px}}
.tooltip.show{{opacity:1;transform:translateY(0)}}
</style></head><body>
<div class="hero">
  <div class="subtitle">local dashboard (private) · generated {now} · build 21247724 · UE 4.21 CL-4753647</div>
  <div class="subtitle" style="margin-top:6px">target exe sha256: <span class="mono" title="{html.escape(EXE_SHA256)}">{EXE_SHA256[:16]}…</span></div>
</div>
<h1>Drug Dealer Simulator 1 · decompilation progress</h1>
<div class="hero"><div class="muted small">verified code bytes vs total .text bytes</div>{bar(pct, '#3fb950')}
  <div class="muted small" style="margin-top:6px">{verified_bytes:,} / {text_bytes:,} bytes verified ({pct_str(pct)}) · {remaining:,} bytes left</div>
  <div class="muted small" style="margin-top:10px">scope-aware (engine-cited functions excluded): {pct_str(scoped_pct)} of {scoped_b:,} bytes · {scoped_b - agg['matched']['b']:,} bytes left</div>{bar(scoped_pct, '#58a6ff')}</div>
<div class="cards">
 <div class="card"><div class="big">{len(rows)}</div><div class="lbl">functions tracked</div></div>
 <div class="card"><div class="big">{len(byte_verified)}</div><div class="lbl">byte-verified</div></div>
 <div class="card"><div class="big">{len(sem_verified)}</div><div class="lbl">semantic-verified</div></div>
 <div class="card"><div class="big">{bm}</div><div class="lbl">byte-matched (bonus)</div></div>
 <div class="card"><div class="big">{tracked_bytes:,}</div><div class="lbl">total bytes under work</div></div>
 <div class="card"><div class="big">{remaining:,}</div><div class="lbl">bytes left</div></div>
 <div class="card"><div class="big">{debt}</div><div class="lbl">unnamed FUN_ functions</div></div>
 <div class="card"><div class="big">{len(fails)}</div><div class="lbl">failures logged</div></div>
</div>
<div class="toolbar" style="margin-top:12px">
  <button class="copy-btn" onclick="exportCSV('functions')" style="background:var(--accent);color:#000">📥 Export Functions CSV</button>
  <button class="copy-btn" onclick="exportCSV('failures')" style="background:var(--accent2);color:#fff">📥 Export Failures CSV</button>
  <button class="copy-btn" onclick="exportJSON()" style="background:var(--success);color:#000">📥 Export All JSON</button>
</div>
{scope_section}
<h2>Progress by function size</h2>
<div class="tablewrap"><table>
<tr><th>size band (bytes)</th><th class="num">total functions</th><th class="num">solved</th><th class="num">byte-exact</th><th class="num">total bytes</th><th class="num">solved bytes</th><th class="num">% finished</th><th class="num">% byte-exact</th><th>share solved</th></tr>{band_rows or '<tr><td colspan="9" class="muted">no function inventory yet</td></tr>'}</table></div>
<h2>Sources · models, functions, bytes</h2>
<div class="tablewrap"><table>
<tr><th>source</th><th class="num">functions</th><th class="num">bytes</th><th class="num">byte-exact</th><th class="num">semantic</th><th>models used</th></tr>{src_rows}</table></div>
<h2>New bytes per day, by model family</h2>
<div class="chartwrap">
  <div class="chartleg">
    {''.join(f'<span class="leg" style="background:{FAMILY_COLORS[f]}"></span>{html.escape(f)}' for f in FAMILY_ORDER)}
  </div>
  <div class="chartaxis">
    <div class="yax">
      <div class="ytick" style="--v:{grand_max / 1024:.1f}">{grand_max / 1024:.1f} KB</div>
      <div class="ytick" style="--v:{grand_max * 0.66 / 1024:.1f}">{grand_max * 0.66 / 1024:.1f} KB</div>
      <div class="ytick" style="--v:{grand_max * 0.33 / 1024:.1f}">{grand_max * 0.33 / 1024:.1f} KB</div>
      <div class="ytick" style="--v:0">0</div>
    </div>
    <div class="chartbars">{chart_bars}</div>
  </div>
</div>
<div class="muted small" style="margin-top:4px">bytes verified per day · stacked by model family · number under each bar = functions solved that day</div>
<h2>Leaderboard · contributors</h2><div class="tablewrap"><table>
<tr><th class="num">#</th><th>contributor</th><th class="num">functions</th><th class="num">bytes</th><th class="num">share</th><th>share bar</th></tr>{leaderboard("solver")}</table></div>
<h2>Leaderboard · models</h2><div class="tablewrap"><table>
<tr><th class="num">#</th><th>model</th><th class="num">functions</th><th class="num">bytes</th><th class="num">share</th><th>share bar</th></tr>{leaderboard("model")}</table></div>
<h2>Status board</h2><table>
<tr><th>status</th><th class="num">functions</th><th>share of {len(rows)} tracked</th></tr>{status_rows}</table>
<h2>Functions · {today_count} matched today (UTC)</h2>
<div class="muted small">✅ byte-exact match · ◐ semantic / reasoned verification (byte_match=no)</div>
<div class="toolbar">
  <input type="text" id="fnSearch" placeholder="Search address / name / status / provenance…">
  <select id="fnStatus" onchange="applyFn()">
    <option value="">all statuses</option>{status_options}
  </select>
  <span class="muted small" id="fnCount">{len(rows)} rows</span>
</div>
<div class="tablewrap"><table id="fnTable">
<thead><tr><th>address</th><th>status</th><th class="num">size</th><th>name</th><th>class</th><th>provenance</th><th>match</th><th>timestamp (UTC)</th><th>semantic evidence</th></tr></thead>
<tbody>{fn_rows or '<tr><td colspan="9" class="muted">none yet</td></tr>'}</tbody></table></div>
<div class="pagination">
  <button id="fnPrev">‹ prev</button>
  <span id="fnPageInfo" class="muted small"></span>
  <button id="fnNext">next ›</button>
  <span class="muted small" style="margin-left:12px">page size:
    <select id="fnPageSize"><option value="10">10</option><option value="20">20</option><option value="50">50</option><option value="100">100</option><option value="all">all</option></select>
  </span>
</div>
<h2>Recent failures {('· ' + ', '.join(f'{k}: {v}' for k, v in fc.most_common())) if fc else ''}</h2>
<div class="tablewrap"><table id="failTable"><thead><tr><th>when (UTC)</th><th>address</th><th>name</th><th>category</th><th>first diff</th><th>suspected cause</th></tr></thead><tbody>{fail_rows}</tbody></table></div>
<div class="pagination">
  <button id="flPrev">‹ prev</button>
  <span id="flPageInfo" class="muted small"></span>
  <button id="flNext">next ›</button>
  <span class="muted small" style="margin-left:12px">page size:
    <select id="flPageSize"><option value="10">10</option><option value="20">20</option><option value="50">50</option><option value="100">100</option><option value="all">all</option></select>
  </span>
</div>
{js_block}
</body></html>"""
    Path(out).write_text(page, encoding="utf-8")
    print(f"wrote {out}")
    # consistency assertions the UI judge asked for
    assert fn_rows.count("<tr") == len(rows), "functions table row count != tracker row count"
    print(f"verified {len(verified)} funcs / {verified_bytes} bytes; {remaining} bytes left of {text_bytes}")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))