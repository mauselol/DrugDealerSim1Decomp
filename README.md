# Drug Dealer Simulator 1 - decompilation

> **Using an AI model on this project? Make it read [`AGENTS.md`](AGENTS.md) first.**
> It is the single entry point: setup, toolchain, directory layout, the solve loop,
> verification, standards and troubleshooting are all there. Point your model at that
> file and it can bootstrap the project on its own.

An educational, non-commercial reverse-engineering project that reconstructs
functions of **Drug Dealer Simulator 1** (Steam app 682990, UE 4.21.2) as
readable C++ that compiles to the same machine code as the shipping executable.

**This repository contains no game code, assets, binaries, keys or extracted
content.** You must own a legitimate copy of the game to use anything here -
same model as other decompilation projects: source only, bring your own game.

## What is here

| Path | Contents |
|---|---|
| `src/reconstructed/include/` | 190 reflection-generated stub headers (field layouts from pak metadata) |
| `src/practice/` | Reconstructed function sources |
| `tracker/functions.csv` | The official function tracker (one row per address: status, byte_match, evidence) |
| `tracker/failures.csv` | Append-only failure log (category, first diff, suspected cause) |
| `checker/` | Lint (`ddscheck.py`), tracker gates, merge gate, independent confirmation, dashboard |
| `scripts/` | Pak/inventory tooling, Ghidra runners, Unicorn oracle, relocated-byte checker, slice dispenser |
| `library/` | Markdown notes: compiler quirks, codegen patterns, verification recipes |
| `SOLVE_PROTOCOL.md` | Per-function workflow for solver agents |
| `SEMANTIC_PROTOCOL.md` | Oracle-based verification for functions that can never byte-match |
| `checker/STANDARDS.md` | The Q1-Q14 code standards and the DDS status ladder |

## Requirements

- Your own copy of Drug Dealer Simulator 1 (Steam app 682990).
- Unreal Engine 4.21.2 source (obtain it from Epic's official repository under
  their license - it is **not** included here).
- Visual Studio 2017 Build Tools (MSVC 14.16 / cl 19.16) - the original-era
  compiler; VS2022 works as a fallback for some functions.
- Ghidra 12.2 (or newer) for the analysis project, Python 3.12, Unicorn,
  Capstone for the oracle and differential checks.

## Expected local layout

The scripts default to the layout this project was developed with:

- `C:\drugdealersimdecomp` - this repository (project root)
- `F:\dds-decomp` - bulk data: Ghidra project, inventory, extracted files,
  subagent workspaces (never committed)
- `C:\drugdealersimdecomp\UnrealEngine-4.21.2-release` - the engine source

Adjust the paths in the scripts for your own machine.

## Verification model

A function is `verified` only with an observed **exact byte match** from
`ddscheck.py compare`, or - when an unlinked object can never byte-match because
of relocations - with recorded **SEMANTIC** evidence from the Unicorn oracle
differential (`verified_semantic`). `merge_results.py` refuses unproven rows.

## Status

2,900+ functions reconstructed and verified (see `dashboard` output or the
tracker). This is a long-haul effort: the shipping module has ~108,758
functions.

## Legal

Reconstructed code is derived from the game for interoperability and study;
all rights to the original game and its code remain with their owners. The
tooling in `checker/` and `scripts/` is this project's own work. No game files
are distributed here, and none should ever be added to this repository.
