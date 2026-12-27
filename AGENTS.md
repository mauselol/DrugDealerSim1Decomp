# Rules for AI agents

Goal: C++ that compiles to exactly the bytes of a function in Drug Dealer Simulator, and that a person can read.
To solve a function, follow `.agents/skills/solve/SKILL.md`.

- `python dds.py check ADDR` decides. Only `MATCH` is solved. Never report anything else as solved,
  and never call something "equivalent".
- Never edit `dds.py`, `tools/`, `tests/`, or `functions.csv` to get a match.
- In `src/include/types/` only split `unknown_` blocks to name new fields. Known fields stay as they are.
- One function per file: `src/game/<address>.cpp`. Commit only files that match.
- No assembly, no pragmas, no raw bytes, no decompiler names such as `param_1`.
- Never commit game files, disassembly, local paths, names of people or e-mail addresses.
- Don't push or open a pull request unless the user asked for it.
- Stop after about 10 tries on one function. Delete the file, say what still differs, and pick another.
