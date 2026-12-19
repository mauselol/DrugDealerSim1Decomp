# doctor.py Flags

## `doctor.py` (default)
Full health check for development machines:
- Python version
- Compiler (VS2017)
- EXE hash
- Tracker (functions.csv)
- Build test (compiles and verifies a known-good function)
- Ghidra project exists (optional - shown as SKIP when missing, never fails the run)
- Reflection headers exist

**Exit codes:** 0 = all pass, 1 = any fail

## `doctor.py --ci`
Minimal CI check for GitHub Actions:
- Python version
- Compiler (VS2017)
- EXE hash
- Tracker (functions.csv) - counts functions and verified
- Build test (quick MATCH check)

**Differences from default:**
- Skips Ghidra project check
- Skips reflection headers check
- Faster (no Ghidra dependency)
- Used in `.github/workflows/check.yml`

**Exit codes:** 0 = all pass, 1 = any fail

The Ghidra project check is informational: a solver-only PC without Ghidra still
passes (the check shows SKIP instead of PASS/FAIL).
Machine-readable output:
```json
{
  "checks": [
    {"name": "Python", "ok": true, "message": "Python 3.12.0 OK"},
    {"name": "Compiler", "ok": true, "message": "Compiler works (version unknown)"},
    {"name": "EXE Hash", "ok": true, "message": "EXE hash OK: 304a6bcf..."},
    {"name": "Tracker", "ok": true, "message": "Tracker OK: 4389 functions, 1445 verified"},
    {"name": "Build Test", "ok": true, "message": "Build test OK: MATCH"}
  ],
  "all_passed": true
}
```

## Build Test Details

The build test compiles a known-good solved function (the smallest complete pack) and runs `check.py` to verify it produces MATCH.

## Counting: doctor vs leaderboard

`doctor.py` counts only `status == verified` rows ("1445 verified"), while
`checker/leaderboard.py` counts `verified` **plus** `verified_semantic`
("4389 verified"). Both are correct for their purpose - doctor reports the
byte-exact subset, the leaderboard counts all proven work.

This ensures:
- Compiler is working
- VS2017 toolchain is accessible
- `check.py` pipeline works end-to-end
- Tracker has at least one verified function

## Common Failures

| Check | Failure | Fix |
|-------|---------|-----|
| Python | Version < 3.12 | Install Python 3.12+ |
| Compiler | vcvars64.bat not found | Install VS2017 Build Tools with VC++ 2017 v141 toolset |
| EXE Hash | Mismatch | Copy correct Steam EXE to `C:\dds-root\dds-decomp\work\exe-copy\` |
| Tracker | functions.csv missing/corrupt | Re-run `bootstrap.py` or restore from backup |
| Build Test | MATCH failed | Run `python scripts/solve.py 0x140239520 --auto` to re-verify |

## Usage in CI

```yaml
# .github/workflows/check.yml
- name: Health Check
  run: python scripts/doctor.py --ci
```