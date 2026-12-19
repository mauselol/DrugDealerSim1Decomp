# Library Vault Index

This directory contains markdown notes organized by topic for the DDS1 decompilation project.

## Contents

| File | Description |
|------|-------------|
| `codegen.md` | **Diff pattern → source lever cheat sheet**. Maps instruction diff patterns to C++ source fixes and compiler flags. Essential for debugging `check.py` output. |
| `patterns.md` | Common code patterns encountered in DDS1 (UE4.21 patterns, calling conventions, common intrinsics). |
| `compiler-notes.md` | MSVC 19.16 (VS2017 v141) quirks, flag interactions, and version-specific behaviors. |
| `provenance.md` | Guidelines for `// src:` tags, acceptable sources (RTTI, reflection, UE4.21, DDS2, modding), and naming conventions. |
| `tooling.md` | Notes on Ghidra scripts, emulator setup, Capstone usage, and other tooling internals. |

## Quick Links

- **Start here when stuck:** `codegen.md` — look up the diff pattern from `check.py` output
- **Naming a function:** `provenance.md` — acceptable sources and format
- **Compiler flags:** `compiler-notes.md` — when to use `/Od`, `/Gs0`, `/fp:fast`, etc.
- **Ghidra automation:** `tooling.md` — headless analysis, decompilation batch scripts

---

## Conventions

- All notes should be **factual**, with address evidence where possible
- Mark private/unknown types as **Q5 debt** until promoted to shared headers
- Reference standards by rule number (Q1-Q14) from `checker/STANDARDS.md`
- Date entries: `YYYY-MM-DD` format