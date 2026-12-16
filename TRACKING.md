# Tracking matched / failed functions

Yes — this is exactly the f4decomp model (claim → check → submit/giveup with
`tried / still_differs / suspected_cause`), adapted to a local tracker.
Implemented in `checker/tracker.py`; data in `tracker/functions.csv` +
`tracker/failures.csv` (initialised, headers only — no fake rows).

## The files

| File | One row per… | Key fields |
|---|---|---|
| `tracker/functions.csv` | function/global | address, name, provenance (`// src:` source), class, unit, flags, **status**, byte_match, semantic_test, second_build, standards_version, attempts, last_checked, notes |
| `tracker/failures.csv` | failed attempt (append-only) | date, address, attempt #, category, first_diff, suspected_cause, notes — the "give-up note" the next attempt starts from |

Status ladder: `unidentified → identified → decompiled → reconstructed → verified`
(verified is gated: `set status=verified` is **refused** unless evidence exists —
`--semantic "<test>"` or `--byte-match yes`; the Q7 integration rule's paperwork half).

Failure categories (F4-inspired): `compile_error`, `mismatch`, `semantic_fail`,
`lint_refused`, `missing_header`, `unknown_signature`, `blocked`.

## Daily loop per function

```powershell
# 1. register (provenance: reflection|RTTI|UE4.21|DDS2-twin|community|reasoned)
python checker\tracker.py add 0x140001000 CalcMixQuality reflection --class UMixLib --unit Drugs
# 2. decompile into the .cpp, then:
python checker\ddscheck.py lint <file.cpp> --tracker tracker\functions.csv
python checker\tracker.py set 0x140001000 status=reconstructed
# 3a. success with evidence:
python checker\tracker.py set 0x140001000 status=verified --semantic "12/12 differential cases vs original (mixing pilot)"
# 3b. failure - ALWAYS log it (never silently drop):
python checker\tracker.py fail 0x140001000 mismatch --diff "insn #14: orig jae / cand jb" --cause "comparison phrasing; try !(a<b) form"
# 4. review:
python checker\tracker.py stats
python checker\tracker.py list --status decompiled
```

## Reviews that keep the project honest

- **`stats` after every session:** verified %, byte-matched count, failure
  categories (a spike in `unknown_signature` means stop and go back to
  reflection/pak evidence; a spike in `missing_header` means a header wave, Q5).
- **Debt list:** `FUN_` placeholders and Q5/Q14 flags shrink only via real
  provenance/header work — no closing debt by renaming guesses.
- **Failures feed the next attempt:** read the last `failures.csv` rows for a
  function before retrying (F4's "read earlier give-up reasons first").
- **Second-build column (Q13):** when a twin build exists (other branch,
  console lineage, DDS2 twin), record whether the same source verified there.

`ddscheck.py` lint output rule-ID upgrade (Q1–Q14 prefixes) is the remaining
checker task and lands before the first real function is tracked.
