# SOLVE_PROTOCOL.md — Per-Function Solve Workflow (Detail)

This document expands on AGENTS.md Section 4 with step-by-step detail for the autonomous solve loop.

---

## Overview

The solve loop operates on **function packs** — self-contained directories containing everything needed to solve one function:

```
packs/main/0xADDR/
├── pack.json              # Metadata: address, size, flags, accept_also, signature, provenance
├── starter.cpp            # Source file (edited in place by solve.py)
├── original.bin           # Original function bytes from EXE
├── original.asm           # Real disassembly of original.bin (Capstone)
└── best_attempts.json     # History: [{"code": "...", "diff_bytes": N, "note": "...", "status": "..."}]
```

---

## Step 1: Pick a Function

```bash
python scripts/task.py --list --max-size 512 --json
```

**Output:** JSON array of functions sorted by `attempts` (fewest first), then `size` (smallest first). Each entry includes `addr`, `size`, `attempts`, `status`, `pack` path, `last_note`, `best_diff_bytes`.

**Pick the first entry** — this ensures you get the "easiest" unsolved function.

---

## Step 2: Autonomous Solve

```bash
python scripts/solve.py 0xADDR --auto --max-attempts 5 --json
```

This single command executes the full loop:

### 2.1 Claim
- Creates GitHub Draft PR: `CLAIM: 0xADDR` (or local CSV claim)
- Records agent, model, harness
- TTL: 2 hours (local) or stale detection (PR)

### 2.2 Load Pack
- Reads `pack.json` for metadata
- Loads `starter.cpp` (or best prior attempt from `best_attempts.json`)

### 2.3 Iterate (up to `--max-attempts`)
For each attempt:
1. **Run check.py** on current `starter.cpp`
2. **Parse JSON result**:
   - `MATCH` (exit 0) → **Success**
   - `EQUIVALENT` (exit 4) → Run `prove.py` for semantic proof
   - `DIFFERS` (exit 1) → Apply fix strategy
   - `COMPILE_ERROR` / `LINT_REFUSED` → Apply fix strategy
3. **Apply fix** based on `reason`:
   - `possible_return_value_mismatch` → Fix return logic
   - `regalloc` → Reorder locals, add `__restrict`
   - `schedule` → Reorder statements
   - `frame` → Adjust stack allocation
   - `byte_mismatch_at_0x...` → Fix first differing byte
4. **Update `best_attempts.json`** with current code, diff, note
5. **Repeat** or exit

### 2.4 On Success (MATCH)
- Records result row (JSON printed to stdout)
- Marks GitHub PR ready for review (`gh pr ready`)
- Releases claim

### 2.5 On Failure (max attempts)
- Records `failed` row with `best_code`, `category`, `tried`, `still_differs`, `suspected_cause`
- Updates `best_attempts.json` for next agent
- Releases claim

---

## Step 3: Manual Iteration (If Needed)

If `--auto` fails or you want control:

```bash
# 1. Claim
python scripts/claim.py claim 0xADDR --pr --model "your-model" --harness "your-harness"

# 2. Edit starter.cpp manually
# 3. Test
python scripts/check.py packs/.../starter.cpp --pack packs/... --json

# 4. Repeat edit/test until MATCH

# 4. Mark PR ready
python scripts/claim.py ready 0xADDR --pr
# Or release if giving up
python scripts/claim.py release 0xADDR --pr
```

---

## Fix Strategies (from `library/codegen.md`)

| `check.py` Reason | Fix Strategy |
|-------------------|--------------|
| `possible_return_value_mismatch` | Fix return logic: use correct condition, ensure `bool` vs `int` matches original |
| `regalloc` | Reorder local declarations; add `__restrict` to pointer params |
| `schedule` | Reorder independent statements; use temporaries |
| `frame` | Add/remove dummy locals; use `/Gs0` flag |
| `byte_mismatch_at_0x...` | Check Capstone diff in `check.py` output; fix first differing instruction |

---

## Recording Results

`solve.py` prints a JSON result row to stdout on completion:

```json
{
  "result": "MATCH|FAILED",
  "address": "0x140239520",
  "attempts": 1,
  "pr_url": "https://github.com/.../pull/123",
  "diff_bytes": 0,
  "best_code": "..."
}
```

**Manual recording** (if not using `solve.py`): Append to `results.csv` in your workspace:

```csv
addr,size,name,class,status,byte_match,solver,model,orig_hex,cand_hex,first_diff,cause,notes
0x140239520,8,IsHandleEqual,unknown,verified,yes,Nuhhder,model,<hex>,<hex>,,, 
```

---

## Submitting (PR)

1. **Commit** the solved source to `src/practice/<addr>_<Name>.cpp` and the results row (`results.csv`)
2. **Push** your claim branch
3. **Open the PR** (or reuse the claim draft PR) and mark it ready
4. **CI** (`.github/workflows/verify.yml`) runs `checker/verify_pr.py` (row validation, no tracker hand-edits, no binaries) + lint of changed `.cpp`
5. **Review locally** on a machine with the game: `python scripts/review_pr.py <PR#> --repo <clone> [--prove]`
6. **Maintainer merges** → the `merge-results` Action updates `tracker/functions.csv` and `LEADERBOARD.md`

---

## Troubleshooting

| Issue | Fix |
|-------|-----|
| `check.py` returns `ERROR` | Check stderr in JSON output; usually missing `pack.json` or `original.bin` |
| Compile fails with "cannot open source file" | Ensure `compile.bat` paths are correct; use absolute paths |
| `check.py` says `LINT_REFUSED` | Run `python checker/ddscheck.py lint file.cpp` for details |
| `solve.py` loops same fix | Clear `best_attempts.json`; the fix logic may be stuck |
| Claim refused | Another agent has it; wait or pick another function |
| PR stuck in draft | Mark ready with `claim.py ready` or `gh pr ready` |