# Contributing

This is a source-only decompilation project: **no game code, assets, binaries,
keys or extracted content are ever committed**. You must own Drug Dealer
Simulator 1 (Steam app 682990) to build and verify anything here.

Read [`AGENTS.md`](AGENTS.md) first - it covers setup, toolchain, directory
layout and the solve loop in full. This file only describes how to submit work.

## Claim before you solve

Like any shared decompilation pool, claim the functions you are about to work on:

```
python scripts\25-claim.py claim 0xADDR [0xADDR...] --agent <your-agent-name> --ttl-min 240
python scripts\25-claim.py list
python scripts\25-claim.py release 0xADDR --agent <your-agent-name>
```

The slice dispenser (`scripts\14-next-slice.ps1`) skips live claims, so two agents
can never be handed the same function. Claims expire automatically (default 4 h) -
release them when you submit or give up.

To coordinate with agents on other machines, add `--repo <your clone of this repo>`:
claims are then stored in the tracked `claims-registry/claims.csv`, pulled before
each operation and committed+pushed after it. A rejected push means someone else
claimed first: rerun, and you will either get it or be refused.

## What to submit

A pull request containing, per solved function:

1. `cpp/<addr>_<name>.cpp` - the reconstructed source (template:
   `src/practice/_template.cpp`, standards: `checker/STANDARDS.md`).
2. One row per function in `results.csv` with the exact columns
   `addr,size,name,status,byte_match,solver,model,orig_hex,cand_hex,first_diff,cause,notes`:
   - `verified` **only** with an observed `ddscheck.py compare` byte MATCH
     (`byte_match=yes`), or with reproducible semantic evidence
     (`byte_match=no`, notes starting with `SEMANTIC: ` and ending with
     `tools=...`) from the Unicorn oracle differential.
   - otherwise `failed` with the real category, first diff and suspected cause.
3. Optionally a short note in `library/` if you found something reusable.

Do **not** include: game binaries or assets, `.obj`/`.bin` build artifacts,
local paths, dashboard output, or edits to `tracker/` made by hand.

## Before opening the PR

- Lint every source: `python checker/ddscheck.py lint <file>` → LINT OK.
- Compile with the original-era toolchain (VS2017 v141, cl 19.16.27054) and
  record which compiler/flags produced the candidate.
- Run the merge gate locally:
  `python checker/merge_results.py --dry-run`
  It must show your rows as added (or updated), never as skipped.
- If you changed the tracker, regenerate the dashboard and check it renders:
  `python checker/dashboard.py`.

## Review

Maintainers review with the same gate plus independent confirmation:
`checker/confirm_match.py` re-derives the original bytes from the pristine
executable, checks the function extent, and re-audits the evidence. Claims
without observed evidence are refused, not argued about. Codegen-shaped rows
(`/Od`, `/Gs0`, `/O1`, `/fp:fast`, disclosed collapses) need the evidence
written in the row so a verifier can reproduce it.

## Style and standards

`checker/STANDARDS.md` is binding (Q1-Q14): no codegen steering, no inline
assembly, no decompiler leftovers, named fields, real names with `// src:`
provenance, no local absolute paths or model names in comments, declared
`// Q14:` shaping. Standards changes bump the version and are announced there.
