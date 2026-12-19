# AGENTS.md - DDS1 Decompilation: AI-Agent Quickstart

**Target:** Drug Dealer Simulator 1 (Steam app 682990, build 21247724, UE 4.21.2)  
**Goal:** Reconstruct each function as readable C++ that compiles to **byte-exact** machine code (or semantically equivalent via oracle differential).

---

## 🤖 AI AGENT QUICKSTART (Read This First)

### Prerequisites
- Windows 10/11 x64 with PowerShell 5.1+ (7+ recommended)
- Admin rights (for VS2017 Build Tools install)
- Steam copy of Drug Dealer Simulator 1 (build 21247724)
- Epic Games account with UE 4.21.2 source access

### One-Command Bootstrap
```powershell
# 1. Clone repo
git clone https://github.com/rethiocantalt/DrugDealerSim1Decomp C:\drugdealersimdecomp
cd C:\drugdealersimdecomp

# 2. Run bootstrap (installs everything, verifies)
python scripts/bootstrap.py --verify-only  # shows what's missing
python scripts/bootstrap.py --skip-ghidra  # solver PC - Ghidra is NOT needed
python scripts/bootstrap.py                # full setup, incl. Ghidra analysis
#   minutes without Ghidra (--skip-ghidra);
#   the first Ghidra analysis takes 2-4 hours (it runs unattended)

# 3. Verify environment
python scripts/doctor.py
# Must print "ALL CHECKS PASSED"
```

### Solve Functions (Autonomous Loop)
```powershell
# 1. Pick a function (smallest first; jq optional - any JSON reader works)
python scripts/task.py --list --max-size 50 --count 1 --json

# 2. Claim + solve (one command, heuristic auto-fix loop)
python scripts/solve.py 0x141a1c1ad --auto --max-attempts 5
#    ^ use any address printed by step 1; a verified address is refused unless --force

# 3. Any other function:
python scripts/solve.py 0xADDR --auto
```

No tiers, no restrictions - everyone is equal. Claims expire after 2 hours (local)
or 7 days (PR). The leaderboard (`checker/leaderboard.py` → `LEADERBOARD.md`) shows
who is contributing what models.

### Key Commands Reference
| Task | Command |
|------|---------|
| List available functions | `python scripts/task.py --list --max-size 128 --json` |
| List by exact size (e.g. 32 B) | `python scripts/task.py --list --min-size 32 --max-size 32 --json` |
| List by size band, fewest attempts first | `python scripts/task.py --list --min-size 16 --max-size 64 --by attempts --count 10 --json` |
| Function context + history (tracked addresses) | `python scripts/task.py 0xADDR --json` (open-pool addresses: use `--list`) |
| Build + diff + quick check | `python scripts/check.py file.cpp --pack dir --json` |
| Full semantic proof | `python scripts/prove.py 0xADDR --pack packs/main/0xADDR --record --json` |
| Review a submitted PR locally | `python scripts/review_pr.py <PR#> --repo <clone> [--prove] [--json]` |
| Health check | `python scripts/doctor.py --json` / `--ci` |
| Claim a function (PR) | `python scripts/claim.py claim 0xADDR --pr --model <model> --harness <harness>` |
| Claim info / list / status | `python scripts/claim.py info 0xADDR --json` · `list --json` · `status --json` |
| Release a claim | `python scripts/claim.py release 0xADDR --pr` |
| Leaderboard | `python checker/leaderboard.py` → `LEADERBOARD.md` |

Most Python commands support `--json` (task.py, check.py, prove.py, solve.py, doctor.py,
phase2.py, claim.py list/info/status, readability.py); bootstrap.py, generate_packs.py
and claim.py claim/release do not.

### Documentation Index
| Doc | Purpose |
|-----|---------|
| `AGENTS.md` | This file - quickstart & reference |
| `BOOTSTRAP.md` | `bootstrap.py` internals, selective re-run, paths |
| `DOCTOR_FLAGS.md` | `doctor.py --ci` vs default, JSON output |
| `RELEASE_USAGE.md` | GitHub Release asset download/extract/verify |
| `MAIN_PACK_EXAMPLE.md` | Real `pack.json`/`starter.cpp`/`original.bin` structure |
| `FIRST_PR_WALKTHROUGH.md` | End-to-end first PR: claim → solve → CI → merge |
| `SOLVE_PROTOCOL.md` | Per-function workflow, fix strategies, troubleshooting |
| `SEMANTIC_PROTOCOL.md` | Oracle differential (relocated-match + Unicorn) |
| `checker/STANDARDS.md` | Q1-Q14 rules, status ladder, REFUSE/FLAG |
| `library/codegen.md` | Diff pattern → source lever cheat sheet |

---

## 1. Project Overview

Source-only decompilation of **Drug Dealer Simulator 1** (Steam app **682990**, build **21247724**, UE **4.21.2**). Reconstruct each shipping executable function as readable C++ that compiles with VS2017 (MSVC 19.16.27054) to **byte-exact** machine code, or semantically equivalent via Unicorn oracle differential.

**Legal:** Educational, non-commercial, interoperability research. Must own the game. No leaked/confidential material. Provenance: pak reflection, exe RTTI/strings, public UE 4.21 source, DDS2 twins, public modding facts.

---

## 2. Requirements

| Need | Specification |
|------|---------------|
| OS | Windows 10/11 x64 |
| Shell | PowerShell 5.1+ (7+ recommended) |
| Python | 3.12+ (`pip install pefile lief unicorn capstone ghapi`) |
| Compiler | **VS2017 Build Tools** v141 (cl 19.16.27054) |
| Fallback | VS2022 (cl 14.44) - only when v141 lacks feature; record `cl144` |
| Engine | UE 4.21.2 source (Epic license, cite only) |
| Decompiler (optional) | Ghidra 12.2+ + JDK 25 - only for decompiled-C logs / pack enrichment; never needed to claim, generate a pack, solve or check |
| Game | Your own DDS1 Steam install |

**EXE:** `DrugDealerSimulator-Win64-Shipping.exe`  
**SHA-256:** `304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17` (pin)

> **Ghidra is optional.** Claiming, generating a pack, solving and checking
> (`claim.py` → `generate_packs.py` → `solve.py` → `check.py`) never use it.
> You only need Ghidra for decompiled-C listings and Ghidra-based reflection /
> pack enrichment. On a solver-only PC run `bootstrap.py --skip-ghidra` (or rely
> on `doctor.py --ci`, which does not check Ghidra).

---

## 3. Repository Layout

```
C:\drugdealersimdecomp\                 # Repo (committed)
├── AGENTS.md  README.md  BOOTSTRAP.md  DOCTOR_FLAGS.md  RELEASE_USAGE.md
├── MAIN_PACK_EXAMPLE.md  FIRST_PR_WALKTHROUGH.md  SOLVE_PROTOCOL.md  SEMANTIC_PROTOCOL.md
├── equivalent.txt  LEADERBOARD.md (generated)  claims/ (local, gitignored)
├── scripts/                            # All tooling
│   ├── bootstrap.py       # One-command setup
│   ├── doctor.py          # Health check
│   ├── check.py           # Unified verifier (lint→compile→diff→quick-check)
│   ├── task.py            # Function picker + history
│   ├── solve.py           # Autonomous solve loop
│   ├── claim.py           # GitHub Draft PR claims (no tiers, 2h TTL)
│   ├── prove.py           # Full semantic proof
│   ├── generate_packs.py  # Pack generator (per address; --all for everything)
│   ├── enrich_packs_asm.py  # Regenerate pack original.asm
│   ├── verify_pr.py         # Local PR verification
│   ├── uasset_to_json.py     # UAsset → JSON inventory
│   └── ...                  # + legacy numbered scripts (00-26)
├── checker/
│   ├── ddscheck.py        # Standards lint + Capstone diff
│   ├── merge_results.py   # Tracker gate
│   ├── confirm_match.py   # Independent re-verification
│   ├── leaderboard.py     # Contributor/model leaderboard
│   ├── readability.py     # Phase 2 metrics
│   └── STANDARDS.md       # Q1-Q14 rules
├── library/
│   ├── codegen.md         # Diff pattern → source lever cheat sheet
│   └── README.md          # Vault index
├── tracker/
│   ├── functions.csv      # Official record (never edit directly)
│   └── failures.csv       # Append-only log
├── packs/                 # Function packs (bulk in Release)
│   └── main/              # 26.5k packs from the Release tarball; other packs are
│                          #   generated on demand (generate_packs.py / solve.py)
├── src/                   # Reconstructed sources
│   ├── practice/          # Solved function sources
│   ├── game/              # Phase 2 cleanup target (created during Phase 2 - not present yet)
│   └── reconstructed/     # Reflection headers
├── .github/
│   ├── workflows/         # CI + stale claim cleanup
│   └── ISSUE_TEMPLATE/    # Message board
└── equivalent/            # Semantic proof artifacts
```

**Bulk data (never committed):** `C:\dds-root\dds-decomp\` (`DDS_ROOT` overrides it for bootstrap/task/generate_packs; most other tools assume the default)
- `work/exe-copy/` — hash-pinned EXE
- `ghidra-projects/` — analyzed Ghidra project
- `subagents/` — solver workspaces

---

## 4. The Autonomous Solve Loop

### 4.1 Pick a Function
```bash
git pull   # keep tracker + pool current (multi-PC; skip if this workspace has no git history)
python scripts/task.py --list --max-size 50 --json
```
Lists functions from the **open pool** (`candidates-open.csv`), excluding anything already verified in `tracker/functions.csv`. Sorted by **fewest attempts first, then smallest size**. Each entry includes the pack path (if one exists), attempt count, last note, and best prior diff/status.

> **Multi-machine caveat:** the tracker in this repo is the only shared record between PCs.
> Always `git pull` before listing, generating or solving - otherwise you may work on a
> function another machine already solved. (Even then, `solve.py` and
> `generate_packs.py` refuse verified addresses unless `--force`.)

### 4.2 Claim the Function
```bash
python scripts/solve.py 0xADDR --auto --max-attempts 5
```
`--pr` claims via a GitHub Draft PR (otherwise a local CSV claim); `--model`/`--harness` tag the claim.

This single command:
1. **Refuses already-verified functions** (tracker is the shared record across machines - `git pull` first; `--force` to redo)
2. **Claims** via GitHub Draft PR (`CLAIM: 0xADDR`) or local CSV (expires after 2 hours)
3. **Loads pack** (`pack.json`, `starter.cpp`, `original.bin`, `best_attempts.json`), generating it on demand if missing
4. **Iterates**: edit → `check.py` → parse JSON → fix first diff → repeat
5. **On MATCH**: records result, marks PR ready, releases claim
6. **On failure**: records best attempt, updates `best_attempts.json`

### 4.3 Function Pack Structure
```
packs/main/0x14091f350/
├── pack.json              # Metadata: address, size, flags, accept_also, signature, provenance, globals, standards_checklist, kit_version
├── starter.cpp            # Source (edited in place)
├── original.bin           # Original function bytes from EXE
├── original.asm           # Real disassembly of original.bin (Capstone)
└── best_attempts.json     # History: [{"code": "...", "diff_bytes": 0, "note": "", "status": "MATCH"}]
```

Note: `class_layout` and `callees` are currently always `{}` in generated packs
(see `MAIN_PACK_EXAMPLE.md`). A pack directory should contain all files above;
the tree is regenerated in bulk and may contain incomplete entries - re-run
`python scripts/generate_packs.py --addrs <addr>` if one is broken.

### 4.4 `check.py` — Single-Command Verifier
```bash
python scripts/check.py packs/main/0xADDR/starter.cpp --pack packs/main/0xADDR --json
```
**Pipeline:** lint → compile (vcvars+cl) → extract `.text$mn` → compare → quick-check (heuristic + Unicorn 8-case)  
**Output:** `MATCH` / `DIFFERS: reason` / `EQUIVALENT: regalloc` / `COMPILE_ERROR` / `LINT_REFUSED`  
**Exit codes:** 0=MATCH, 1=DIFFERS, 2=COMPILE_ERROR, 3=LINT_REFUSED, 4=EQUIVALENT

### 4.5 Semantic Equivalence (When Bytes Can't Match)
```bash
python scripts/prove.py 0xADDR --pack dir --record --json
```
Runs: relocated-match (21-relocated-match.py) + in-image Unicorn differential (8 cases).  
On success: writes `equivalent/0xADDR.json` + `equivalent.txt` line.

### 4.6 Submit the Result (PR)

Submissions go through pull requests - never push the tracker directly.

```bash
# 1. Work on a branch (a claim PR branch is fine as the vehicle)
git checkout -b solve/0xADDR-Name

# 2. The PR contains exactly: the solved source + the results row
git add src/practice/0xADDR_Name.cpp results.csv
git commit -m "solve 0xADDR Name"
git push -u origin solve/0xADDR-Name

# 3. Open the PR (draft = claim, ready = submitted for merge)
gh pr create --draft --title "CLAIM: 0xADDR" --body "claim: 0xADDR"
gh pr ready            # or use github.com if gh is not installed
```

Hard rules for a submission PR:

- Never edit `tracker/` by hand and never commit packs, game binaries or EXE
  dumps - `checker/verify_pr.py` refuses those.
- It must add at least one verified function (byte match or a recorded semantic
  proof). Notes-only PRs are welcome separately.
- CI (`.github/workflows/verify.yml`) runs `checker/verify_pr.py` (row schema,
  consistent hex, no tracker edits, no binaries) and `ddscheck` lint on the
  changed `.cpp` files.
- Review it locally on a machine with the game:
  `python scripts/review_pr.py <PR#> --repo <clone> [--prove] [--json]`
  - fetches `refs/pull/<n>/head`, compiles every submitted source against its pack
    with `check.py`, and compares the outcome (MATCH / semantic proof) with the
    orig/cand hex the row itself claims.
- Mark the PR ready; a maintainer merges it.
- On merge the `merge-results` Action runs `checker/merge_results.py --root .` +
  `checker/leaderboard.py` and commits `tracker/` and `LEADERBOARD.md` - the
  leaderboard updates itself from there.

---

## 5. No Tiers - Everyone Is Equal

There are **no tiers and no restrictions**: every agent can claim any function.
The only ranking is the leaderboard (`checker/leaderboard.py` → `LEADERBOARD.md`),
which shows contributors and models by verified functions and bytes.

---

## 6. Claim System (GitHub Draft PRs)

```bash
# Claim via Draft PR (recommended)
python scripts/claim.py claim 0xADDR --pr --model "nemotron-3-ultra" --harness "opencode"
# Creates: gh pr create --draft --title "CLAIM: 0xADDR" --body "claim: 0xADDR\nmodel: ...\nharness: ..."

# Per-function info (state, attempts, near misses, problem reports)
python scripts/claim.py info 0xADDR --json

# Sync local claims from GitHub
python scripts/claim.py sync-github

# Release claim
python scripts/claim.py release 0xADDR --pr
```

**Claim expiry:** local CSV claims expire after 2 hours; GitHub Draft PR claims are
closed by the daily stale-claims Action after 7 days without commits.

The PR is also the submission vehicle (§4.6): the same draft PR can carry the solved
source and results row, so a claim turns into a submission without a new branch.

---

## 7. Solver Discipline (every agent follows this)

- **One function at a time.** Claim it (`claim.py claim ...`), do the work, release it
  (`claim.py release ...`). Claims expire after 2 hours; a crashed agent never blocks
  a function forever.
- **`git pull` before you start.** The tracker is the only shared record between
  machines. Never work from a stale checkout.
- **Honest records only.** `verified` requires an observed exact byte match (or a
  recorded SEMANTIC proof). Never write a match you did not observe - failed rows go
  to `tracker/failures.csv` with the real category, first diff and suspected cause.
- **Max ~6-8 attempts per function**, then record the best attempt in
  `best_attempts.json` and move on.
- **Never edit `tracker/functions.csv` by hand.** Only `checker/merge_results.py`
  updates it, from `results*.csv` rows.
- **The tracker only holds verified rows.** In-progress and failed work lives in
  `tracker/failures.csv` and each pack's `best_attempts.json` - the status ladder
  (identified → decompiled → reconstructed) is a naming convention, not tracker rows.
- **Credit accurately.** `solver` = the human who owns the work, `model` = the model
  that did it. The leaderboard is the only ranking.
- **Search `library/` before solving** and add a short factual note when you learn
  something reusable.
- **Fresh session per task.** Close finished sessions; a session with no workspace
  writes for 15 minutes is considered stuck.

---

## 8. Message Board (GitHub Issues)

Use issue templates for coordination:
- **Function flag** — size wrong, pack broken, missing symbol, checker bug, compile flags
- **Standards question** — Q-rule clarification
- **Missing header** — type/header not in include/

AI files issue → maintainer replies → AI reads reply. No Discord/server needed.

---

## 9. Phase 2: Readability Cleanup

```bash
# Rank files by machine-code-ness (src/game, src/reconstructed, match/slices)
python scripts/phase2.py --list --json

# Single file: pass an ABSOLUTE path until phase2.py resolves relative paths
python scripts/phase2.py C:\drugdealersimdecomp\src\reconstructed\include\BP_Car_C.h --json

# Verify cleanup PR (needs git history; analyzes changed C++ files only)
python checker/readability.py origin/main HEAD --json
# Passes if score decreases (or stays same) + no regression
```

**Metrics:** byte offsets, `FUN_`/`DAT_` names, `t1001` locals, stand-in types (`pad`/`unk`), `extern "C"` on C++ functions.

---

## 10. Compiler Flags

| Shape | Flags | Notes |
|-------|-------|-------|
| Default | `/O2 /GS-` | Primary |
| Unoptimized | `/Od` | Home-store forms, ICU ctors/dtors |
| Stack probe | `/O2 /GS- /Gs0` | Forces `__chkstk` |
| Float compares | `/fp:fast` | Removes `jp` branches |
| Preserve calls | `/O1` | `/O2` tail-collapses |
| Disable inlining | `/Ob0` | When evidence demands |
| Disable FPO | `/Oy-` | When evidence demands |

**Pack.json:** List alternatives in `accept_also`. Changing flags requires byte-match evidence (Q8).

---

## 11. Standards (Q1-Q14)

Enforced by `ddscheck.py lint` — **every rule has a fix suggestion**:

| Rule | Refused | Flagged (debt) |
|------|---------|----------------|
| Q1 | Codegen steering (`_ReadWriteBarrier`, `#pragma optimize`, `volatile` locals, `noinline`) | — |
| Q2 | Inline asm (`__asm`, `_emit`, `naked`) | — |
| Q3 | Decompiler leftovers (`undefined4`, `CONCAT`, `param_1`, `local_18`, `in_EAX`) | — |
| Q4 | Pointer arithmetic for unknown field | Private types for unknown classes |
| Q5 | Redefining shared type | `FUN_` placeholder names |
| Q6 | Name bound to two addresses | — |
| Q7 | Code doesn't fit unit file | — |
| Q9 | — | `FUN_` names |
| Q10 | Model/tool/paths in comments | — |
| Q11 | `/W3` warnings | — |
| Q14 | — | Meaning-preserving shaping (redundant parens/casts) |

---

## 12. Known Failure Classes (Record Honestly)

- **Relocation-only** — raw .obj never matches; use relocated-match + semantic
- **Linker stubs / unwind / CRT glue** - filtered by `C:\dds-root\dds-decomp\inventory\skip-addresses.txt` (used by `14-next-slice.ps1`)
- **Entry fragments** — Ghidra fragment; real body elsewhere
- **Codegen differences** — older MSVC/LTCG emitted something v141 can't
- **Custom ABI / hand asm** (AES-NI, PhysX) — cite engine source instead
- **Oracle blocked** — callee crashes; hook/stub or in-image differential

---

## 13. Troubleshooting

| Problem | Fix |
|---------|-----|
| `cl` not found | Run via `scripts/compile.bat` (handles vcvars) |
| PowerShell quoting fails | Use `scripts/compile.bat` directly |
| Ghidra lock timeout | Remove stale `C:\dds-root\dds-decomp\.ghidra-lock` |
| `.obj` has no `.text$mn` | Check `dumpbin /headers`; try `.text$di`, `.text$x` |
| Merge skips row | Notes must start with `SEMANTIC` when `byte_match=no` |
| Tracker refuses status | Fill `semantic_test` or `byte_match` evidence first |

---

## 14. Reference Documents

See the Documentation Index at the top of this file.

---

## 15. Web Search / Browsing Rule

When a user asks to search the web, look something up, browse a page, or fetch online information:

**If the environment has a `fetch` MCP server** (tools like `fetch_reader`, `fetch_html_to_text`, `http_get`), use it first - it is the cheapest option (no browser window, no credits).

**Otherwise use the built-in `webfetch` tool** (this is the default in most OpenCode installs) - not Playwright, and not by asking the user which tool to use.

**Playwright browser (JavaScript rendering / interaction only):**
- Use ONLY when a page requires JavaScript rendering, clicking, forms, or search engine interaction
- Search engines (DuckDuckGo, Google, Bing) will show CAPTCHAs to automation - agents should NOT use Playwright for search; use direct URLs instead

**Rule priority (agents must follow this order):**
1. `fetch` MCP server tools (if available)
2. built-in `webfetch`
3. Playwright - only if the page requires JavaScript

