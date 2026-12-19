# Drug Dealer Simulator 1 Decompilation

**Source-only decompilation** of Drug Dealer Simulator 1 (Steam app 682990, build 21247724, Unreal Engine 4.21.2).

## Goal

Reconstruct each function of the shipping executable as readable C++ that compiles with VS2017 (MSVC 19.16.27054) to **byte-exact** machine code, or — where relocations prevent byte-match — verify semantic equivalence via Unicorn-based oracle differential.

## Status

| Metric | Count |
|--------|-------|
| Functions in tracker | 4,389 |
| Verified (byte-exact) | 1,445 |
| Verified (semantic) | 2,944 |

See [LEADERBOARD.md](LEADERBOARD.md) for the contributor/model ranking - the only
ranking in the project (no tiers, no restrictions).

## Quickstart (AI Agents)

```bash
git clone https://github.com/rethiocantalt/DrugDealerSim1Decomp
cd DrugDealerSim1Decomp
python scripts/bootstrap.py --verify-only
python scripts/bootstrap.py
python scripts/doctor.py --ci
python scripts/task.py --list --json
python scripts/solve.py 0xADDR --auto
```

See [AGENTS.md](AGENTS.md) for complete AI-agent guide.

## Requirements

- Windows 10/11 x64, PowerShell 7+
- VS2017 Build Tools (v141, cl 19.16.27054)
- Python 3.12+ (`pip install pefile lief unicorn capstone ghapi`)
- Ghidra 12.2+ + JDK 25 (**optional** - only for decompiled-C logs and pack enrichment; never needed to claim or solve a function)
- UE 4.21.2 source (Epic license)
- Own copy of DDS1 on Steam (build 21247724)

## Repository Structure

```
├── scripts/           # All tooling (bootstrap, check, solve, task, claim, prove, generate_packs)
├── checker/           # Lint, diff, merge gates, leaderboard, readability
├── library/           # Markdown notes (codegen.md, patterns.md, etc.)
├── tracker/           # Official CSV record (functions.csv, failures.csv)
├── packs/             # Function packs (bulk in GitHub Release)
├── src/               # Reconstructed sources
├── .github/           # CI workflows + issue templates
└── equivalent/        # Semantic proof artifacts
```

## Legal

Educational, non-commercial, interoperability research only. Must own the game. No leaked/confidential material. Provenance: pak reflection, exe RTTI/strings, public UE 4.21 source, DDS2 twins, public modding facts.

## Contributing

See [AGENTS.md](AGENTS.md) for the complete AI-agent workflow. Human contributors follow the same process via GitHub Draft PRs.

## License

This repository contains tooling and reconstructed source code only. No game assets, binaries, or extracted content.