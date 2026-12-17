# Contributing to DDS1 Decompilation

Welcome! This project reconstructs Drug Dealer Simulator 1 as readable C++ that compiles byte-exact with the original MSVC toolchain. Here's how to get started.

## Prerequisites

See [AGENTS.md](AGENTS.md) for the full machine setup (Windows, VS2017 Build Tools v141, Ghidra 12.2, Python 3.12+, UE 4.21.2 source).

## Workflow

### 1. Claim a function

Before solving, claim the function so nobody else takes it:

```bash
python scripts/25-claim.py claim 0xADDR [0xADDR...] --agent <your-name> --ttl-min 240
```

Claims expire automatically after 4 hours, so a crashed agent can't block a function forever.

### 2. Get a slice

```powershell
powershell -File scripts/14-next-slice.ps1 <your-name> addrs.txt results.csv [-Count 12]
```

This creates a workspace with the addresses to solve and an empty `results.csv`.

### 3. Pre-decompile (once per slice)

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/11b-ghidra-run-locked.ps1 DecompileBatch.java <addrs.txt> 2>&1 | Out-File -FilePath <decompile.log> -Encoding utf8
```

### 4. Solve each function

1. Read the function's block in `decompile.log`
2. Search `library\` for the shape/pattern
3. Write `cpp\<addr>_<name>.cpp` using `src\practice\_template.cpp` as template
4. Lint: `python checker\ddscheck.py lint <file>`
5. Extract original bytes: `python scripts\12-extract-func-bytes.py ...`
6. Compile with MSVC v141: `cl /nologo /O2 /GS- /c ...`
7. Compare: `python checker\ddscheck.py compare <orig> <cand>`
8. Record the row in `results.csv`

### 5. Record results

Each row in `results.csv` needs:

| Column | Description |
|--------|-------------|
| `addr` | Function address (e.g. `0x140239520`) |
| `size` | Function size in bytes |
| `name` | Function name |
| `class` | **Required**: function category (`practice`, `engine`, `game`, `utility`, `unknown`) |
| `status` | `verified`, `verified_semantic`, or `failed` |
| `byte_match` | `yes` or `no` |
| `solver` | Your name |
| `model` | Model used |
| `orig_hex` / `cand_hex` | Original and candidate bytes |
| `first_diff` | First differing byte offset |
| `cause` | Suspected cause of mismatch |
| `notes` | Must start with `SEMANTIC: ` for semantic rows, end with `tools=...` |

### 6. Merge results

```bash
python checker/merge_results.py --root <your-workspace> --dry-run
```

Verify it shows your rows as added, then run without `--dry-run` to merge into the tracker.

### 7. Release claims

```bash
python scripts/25-claim.py release 0xADDR --agent <your-name>
```

### 8. Submit a PR

Push your `cpp\` files and `results.csv` in a pull request. A maintainer will run the merge gate plus `checker\confirm_match.py` before rows count.

## Standards

Read `checker\STANDARDS.md` (Q1-Q14) — it's binding. Key rules:
- No codegen steering (`_ReadWriteBarrier`, `#pragma optimize`, `volatile`, `__declspec(noinline)`)
- Named fields, shared types, real names with provenance
- Clean comments (no local paths or model names)
- Shaping declared with `// Q14:`
- Second-build cross-check flagged

## Questions?

Open an issue using the bug report or feature request template, or reach out in the `#decompilation` channel.
