# Solve protocol (per function) — for controller and solver agents

Rules: **100% byte match only** for `verified`. No exceptions, no "close enough".
Every failure is logged. Never touch `tracker/` directly (agents write their own
`results.csv`; the controller merges).

## Keep the slots full (owner)
- ALWAYS keep 5 solver slots + 1 verifier running - never intentionally idle.
- On every completion: merge its results, then immediately refill that slot
  with the next assignment (same session only if its context is still small,
  otherwise a fresh session - old ones are closed to avoid context stacking).
- Refill priorities: a Muse on the 64-127 band function if that special task is
  open, then the next queued free model, respecting the 2-solver-per-model cap.
- If a model errors (usage limit / unavailable), replace it with a working free
  opencode model in the same slot.

## Solver roster rules (owner)
- At most TWO solvers running the same model (e.g. 2x Muse Ember 1.1), plus at
  most one CHECKER/verifier on that model - a checker is not a solver.
- Never force-stop a solver to enforce this; let it finish its slice and do not
  refill that slot beyond the cap.
- Muse Ember split: one solver on the normal small-function slices, one on the
  64-127 byte function (one function only).
- If a model hits its free-usage limit, replace it with a free opencode model
  that is still available (and respect the 2-solver cap per model).

## Tool usage policy (owner rule: use every tool you can)
For each function, use every applicable tool and record which were used in the
results notes (`tools=ghidra,cl,compare,unicorn,...`):
- Ghidra headless (locked runner) for decompile; UE 4.21 source
  (`C:\drugdealersimdecomp\UnrealEngine-4.21.2-release`) to identify engine code
  and cite `// src: UE4.21 <path>` instead of decompiling stock engine logic;
- cl.exe compile + .text$mn extraction + ddscheck compare for byte verdicts;
- Unicorn oracle (`scripts\13-emulate-func.py`) for any failure whose only diff
  is a relocation, and for behavioural cross-checks of globals/pointers;
- C++ Class Analyzer when installed (pending 12.2 compatibility test);
- x64dbg only in a dedicated runtime session (needs the game running) - not per
  batch agent; note "x64dbg: deferred (runtime session)" when relevant.
A tool skipped on purpose must be justified in the row, never silently omitted.

## Inputs per agent
- Slice file: `F:\dds-decomp\subagents\agent-<n>\addrs.txt` (one `0xADDR` per line)
- Workspace: `F:\dds-decomp\subagents\agent-<n>\` (cpp/, obj/, decompile.log, results.csv)
- Ghidra project (read-only, serialized by lock): `F:\dds-decomp\ghidra-projects\DDS1_21247724`
- Exe copy (read-only): `F:\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe`

## Library first
Before solving, search C:\drugdealersimdecomp\library (Obsidian-compatible markdown
vault) for the function shape you see; after solving, add reusable findings
(codegen quirk, struct layout, verification trick) as a short note with evidence.

## Who runs Ghidra
The CONTROLLER pre-decompiles each slice (one locked batch) into the agent's
workspace as `decompile.log` BEFORE the agent starts. Agents reuse that file and
do NOT re-run Ghidra for the slice addresses. An agent may run Ghidra only for
EXTRA addresses it needs mid-solve (a callee, a call site, a data reference).

## Steps (one function at a time)
1. **Read your pre-made batch decompile** `decompile.log` (if it is missing, run ONE batch run - never per function):
   `powershell -NoProfile -ExecutionPolicy Bypass -File C:\drugdealersimdecomp\scripts\11b-ghidra-run-locked.ps1 DecompileBatch.java F:\dds-decomp\subagents\agent-<n>\addrs.txt > F:\dds-decomp\subagents\agent-<n>\decompile.log 2>&1`
   Parse blocks `=== 0xADDR ... ===END 0xADDR`.
2. **Pick order:** smallest size first.
3. **Write C++** `...\cpp\<addr>_<name>.cpp` following
   `C:\drugdealersimdecomp\src\practice\_template.cpp` (provenance `// src:`,
   real names, named fields, no Q1-Q14 violations).
4. **Lint:** `python C:\drugdealersimdecomp\checker\ddscheck.py lint <file>`
   (must be LINT OK; flags are debt, refusals must be fixed).
5. **Extract original bytes:**
   `python C:\drugdealersimdecomp\scripts\12-extract-func-bytes.py "F:\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe" <addr> <size> ...\obj\<addr>.orig.bin`
6. **Compile (PRIMARY = VS2017 v141, the original toolchain):**
   `cmd /c ""C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 && cl /nologo /O2 /GS- /c /Fo"<abs obj path>" "<abs cpp path>""`
   (cl 19.16.27054, MSVC 14.16.27023). If v141 lacks a header/feature, fall back to
   VS2022 14.44 and record `compiler=14.44` in the row. Function rows must record
   which compiler produced the candidate (`tools=...,cl141` or `cl144`).
7. **Extract .text$mn from the .obj** → `<addr>.cand.bin` (exact snippet):
   ```
   python -c "import struct,sys; d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<H',d,2)[0]; o=struct.unpack_from('<H',d,16)[0]; s=20+o
   for i in range(n):
     h=s+i*40; name=d[h:h+8].rstrip(b'\x00').decode(errors='replace'); raw=struct.unpack_from('<I',d,h+20)[0]; sz=struct.unpack_from('<I',d,h+16)[0]
     if name.startswith('.text'): open(sys.argv[2],'wb').write(d[raw:raw+sz]); print('extracted',name,sz)" <obj> <cand.bin>
   ```
8. **Compare:** `python C:\drugdealersimdecomp\checker\ddscheck.py compare <orig> <cand>`
9. **Record in `results.csv`** (columns: addr,size,name,status,byte_match,solver,model,orig_hex,cand_hex,first_diff,cause,notes):
   - `verified` ONLY on `MATCH (exact bytes)`.
   - else `failed` with category (`mismatch`/`compile_error`/`lint_refused`/`unknown_signature`), first diff and suspected cause.
   - `solver` = human owner credited (`contributor`); `model` = model that did the work.
10. Iterate on the C++ if a mismatch looks fixable (max ~5 attempts), then move on.

## Report
Final message: counts (verified/failed), per-function one-liners with evidence
(orig vs cand hex), and any blockers. Do not claim matches you did not observe.
