# First PR Walkthrough

Complete end-to-end flow for your first function solve and PR submission.

## Prerequisites

1. **GitHub token** with `repo` scope:
   ```powershell
   $env:GITHUB_TOKEN = "ghp_xxxxxxxxxxxx"
   ```

2. **Repository cloned**:
   ```bash
   git clone https://github.com/rethiocantalt/DrugDealerSim1Decomp
   cd DrugDealerSim1Decomp
   ```

3. **Bootstrap complete** (run once):
   ```bash
   python scripts/bootstrap.py --ci
   # Or full bootstrap if first time:
   python scripts/bootstrap.py
   ```

## Step 1: Pick a Function

```bash
# List available functions (smallest first)
python scripts/task.py --list --max-size 512 --json

# Pick one, e.g., 0x14091f350
```

## Step 2: Claim the Function

```bash
# Claim via GitHub Draft PR (recommended for multi-agent)
python scripts/claim.py claim 0x14091f350 --pr --model "nemotron-3-ultra" --harness "opencode"

# Or local claim (single machine):
python scripts/claim.py claim 0x14091f350 --agent "my-agent" --model "nemotron-3-ultra" --harness "opencode"
```

**What happens:**
- Creates Draft PR titled `CLAIM: 0x14091f350`
- PR body includes model and harness metadata
- Local claim recorded in `claims/claims.csv` with TTL (2 hours)

## Step 3: Solve Autonomously

```bash
# Full autonomous solve (claims, iterates, verifies, submits)
python scripts/solve.py 0x14091f350 --auto --max-attempts 10 --pr --model "nemotron-3-ultra" --harness "opencode" --json
```

**What happens internally:**
1. Claims function (if not already claimed)
2. Loads pack from `packs/main/0x14091f350/`
3. Loops up to `--max-attempts`:
   - Runs `check.py` → lint → compile → diff → quick-check
   - If `MATCH`: records result, marks PR ready, releases claim
   - If `DIFFERS`: applies fix strategy, updates `starter.cpp` and `best_attempts.json`
   - If `COMPILE_ERROR`/`LINT_REFUSED`: fixes syntax, retries
4. On success: PR marked ready for review
5. On failure: claim released, best attempt saved

## Step 4: Monitor Progress

```bash
# Watch check.py output in real-time
# Or check PR on GitHub for updates
```

## Step 5: Commit the Result to the PR

The solved source and the results row are what reviewers see:

```bash
git add src/practice/14091f350_*.cpp results.csv
git commit -m "solve 0x14091f350"
git push
```

## Step 6: Local Review (On a Machine With the Game)

```bash
python scripts/review_pr.py 123 --repo C:\drugdealersimdecomp\public-repo --prove
```

- Fetches `refs/pull/123/head` (or use `--branch <name>`)
- Compiles every submitted source against its pack with `check.py`
- Cross-checks the row's `orig_hex`/`cand_hex` against the real bytes
- `--prove` runs `prove.py` for semantic rows
- Exit code 0 = every row is consistent; `--json` for machine output

## Step 7: PR Ready → CI → Merge

1. **solve.py** runs `claim.py ready 0x14091f350 --pr` → marks Draft PR as "Ready for Review"
2. **GitHub Actions** (`verify.yml`) triggers on the PR:
   - Runs `checker/verify_pr.py` (row validation, tracker untouched, no binaries)
   - Lints the changed `.cpp` files
3. **On CI pass**: Maintainer merges PR
4. **On merge**: the `merge-results` Action updates `tracker/functions.csv` and regenerates `LEADERBOARD.md`

## Step 8: Tracker Updated

After merge, the tracker row for `0x14091f350` shows:
```csv
address,name,provenance,class,unit,flags,size,status,byte_match,semantic_test,...
0x14091f350,ProcessDrugEffect,reasoned,unknown,unknown,,48,verified,yes,byte-identical recompile MSVC 19.16 /O2 /GS-,...
```

## Common Commands Reference

| Task | Command |
|------|---------|
| Check status | `python scripts/claim.py status --json` |
| Per-function info | `python scripts/claim.py info 0xADDR --json` |
| List active claims | `python scripts/claim.py list --json` |
| Release claim | `python scripts/claim.py release 0xADDR --pr` |
| Sync GitHub → local | `python scripts/claim.py sync-github` |
| Verify single function | `python scripts/check.py packs/main/0xADDR/starter.cpp --pack packs/main/0xADDR --json` |
| Semantic proof | `python scripts/prove.py 0xADDR --pack packs/main/0xADDR --record --json` |
| Health check | `python scripts/doctor.py --ci` |
| Leaderboard | `python checker/leaderboard.py` |

## Troubleshooting

| Issue | Fix |
|-------|-----|
| `solve.py` stuck on compile | Check `starter.cpp` syntax; run `check.py` manually |
| CI fails on `verify_pr.py` | Ensure tracker updated, standards pass, function solves |
| PR not marked ready | Run `python scripts/claim.py ready 0xADDR --pr` manually |
| Stale claim | Claims expire after 2h (local) or 7 days no commits (GitHub) |

## Tips

- Use `--json` flags for programmatic parsing
- Check `best_attempts.json` in pack dir for prior work
- `claim.py info 0xADDR --json` shows attempts, near misses, problem reports
- `original.asm` in each pack has the real disassembly of the function