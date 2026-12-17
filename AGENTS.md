# AGENTS.md - DDS1 decompilation: setup and working guide for AI agents

You are an AI coding agent. This file is the single entry point: read it fully, then
follow it step by step. The human you are working with owns the project and a
legitimate copy of the game.

---

## 1. What this project is

A source-only decompilation of **Drug Dealer Simulator 1** (Steam app **682990**,
build **21247724**, UE **4.21.2**, `++UE4+Release-4.21-CL-4753647`). The goal is to
reconstruct each function of the shipping executable as readable C++ that compiles
with the original-era MSVC toolchain to the **same machine code** (byte-exact), or -
where an unlinked object can never byte-match because of relocations - to verify it
semantically against the original binary with a Unicorn-based oracle differential.

This repository contains **source code and tooling only**: no game binaries, assets,
pak files, keys or extracted content. Everyone must own the game to use it.

Legal scope: educational, non-commercial, interoperability research. Do not publish
game assets, binaries, keys or extracted content. Do not use leaked or confidential
material (no Byterunners/MovieGames source, PDB, dev builds or internal documents).
Provenance may only cite: pak reflection metadata, exe RTTI/strings, public UE4.21
engine source, DDS2 decompile twins, public modding-community facts.

---

## 2. Machine requirements

| Need | What |
|---|---|
| OS | Windows 10/11 x64 (this project was developed on Windows) |
| Shell | PowerShell (5.1 or 7) |
| Python | 3.12+ with `pefile`, `lief`, `unicorn`, `capstone` (`pip install pefile lief unicorn capstone`) |
| Compiler (primary) | **VS2017 Build Tools** - MSVC 14.16.27023, **cl 19.16.27054** (`v141`) |
| Compiler (fallback) | VS2022 Build Tools (MSVC 14.44) - only when v141 lacks a header/feature; record `cl144` in the row |
| Engine source | **UE 4.21.2** source tree (from Epic's official repository, under their license - NOT included here) |
| Decompiler | **Ghidra 12.2** (or newer) + JDK 25 |
| Debugger | x64dbg (only in a dedicated runtime session with the game running - normally deferred) |
| Game | Your own Drug Dealer Simulator 1 install |

Known-good compiler path:
`C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Tools\MSVC\14.16.27023\bin\Hostx64\x64\cl.exe`

---

## 3. Directory layout

Project root (the repo):

```
C:\drugdealersimdecomp\
  AGENTS.md  SOLVE_PROTOCOL.md  SEMANTIC_PROTOCOL.md  README.md
  checker\      lint, tracker gates, merge gate, confirmation, dashboard
  scripts\      pak/inventory tooling, Ghidra runners, oracle, slice dispenser
  library\      markdown notes (patterns, compiler quirks, provenance, tooling)
  tracker\      functions.csv (official tracker), failures.csv (append-only log)
  src\          reconstructed sources + reflection-generated headers
```

Bulk data root (never committed; configurable - the scripts default to `F:\dds-decomp`):

```
F:\dds-decomp\
  tools\                 Ghidra, FModel, UAssetGUI (portable, hash-verified)
  ghidra-projects\       DDS1_21247724.gpr + .rep (analyzed project)
  inventory\             pak-index.csv, all-functions.csv, pdata-functions.csv,
                         engine-functions.csv, reflection.jsonl, skip-addresses.txt,
                         candidates-open.csv, pool-pointer.txt, ...
  work\exe-copy\         hash-checked copy of the shipping exe (never modify)
  subagents\             solver workspaces (each has addrs.txt, decompile.log,
                         cpp\, obj\, results.csv)
  extracted\             pak extraction output (never commit)
  backups\               save-game / project backups
```

Game install (Steam):
`C:\Program Files (x86)\Steam\steamapps\common\DrugDealerSimulator`

Target executable:
`...\DrugDealerSimulator\Binaries\Win64\DrugDealerSimulator-Win64-Shipping.exe`
SHA-256 **`304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17`** (pin).
If the hash differs, stop: you have the wrong build or a modified exe.

Main pak: `DrugDealerSimulator-WindowsNoEditor.pak` (pak v7, plaintext index +
zlib data, not encrypted).

---

## 4. First-time setup

1. Clone this repo to `C:\drugdealersimdecomp` (scripts assume that path by default;
   if you use another root, adjust the constants at the top of the scripts).
2. Install Python dependencies: `pip install pefile lief unicorn capstone`.
3. Install VS2017 Build Tools (v141 toolset), Ghidra 12.2 + JDK 25, and obtain the
   UE 4.21.2 source tree. Put the engine source at
   `C:\drugdealersimdecomp\UnrealEngine-4.21.2-release` (cite it, never decompile it).
4. Create `F:\dds-decomp` (or your bulk-data root) with `tools\`, `inventory\`,
   `work\exe-copy\`, `ghidra-projects\`, `subagents\`, `extracted\`, `backups\`.
5. Copy the shipping exe to `F:\dds-decomp\work\exe-copy\` and verify the SHA-256
   above. Never modify this copy.
6. Run the staged tooling scripts in order (each is idempotent and prints what it does):
   - `powershell -File scripts\00-preflight.ps1` (checks everything)
   - `scripts\01-download-tools.ps1` (downloads pinned tools; nothing runs yet)
   - `scripts\02-install-tools.ps1 -Execute` (extracts portable tools to F:)
   - `scripts\03-inventory-game.ps1` (game install -> inventory)
   - `scripts\05-pak-footer.py`, `06-pak-index-probe.py`, `07-pak-index-inventory.py`
   - `scripts\10-ghidra-prep.ps1` (imports the exe into a Ghidra project)
7. Analyze the Ghidra project once (headless, one JVM at a time, 10G heap;
   `AddressTableAnalyzer` must stay disabled - it OOMs on this binary):
   `powershell -File scripts\11b-ghidra-run-locked.ps1 <Script.java> [args]`
   The analyzed project is `F:\dds-decomp\ghidra-projects\DDS1_21247724`.
8. Optional: `scripts\17-extract-reflection.py` + `scripts\22-gen-headers.py` to
   regenerate the 190 reflection stub headers in `src\reconstructed\include\`.
9. Run `python checker\dashboard.py` to confirm the tracker renders.

---

## 5. The solve loop (one function at a time)

### 5.1 Get a slice
`powershell -File scripts\14-next-slice.ps1 <AgentDir> addrs.txt results.csv [-Count 12] [-MinSize N -MaxSize M]`

- Creates `F:\dds-decomp\subagents\<AgentDir>\` with `addrs.txt` (one `0xADDR`
  per line) and a `results.csv` header.
- Pool: `inventory\candidates-open.csv`; pointer: `inventory\pool-pointer.txt`;
  a `.pool-lock` serializes concurrent runs.
- Pointer mode skips linker stubs/fragments (`skip-addresses.txt`).
- Band mode (`-MinSize/-MaxSize`) takes functions of a size band without advancing
  the pointer.
- Claims (f4decomp-style): before solving, claim your functions so nobody else takes
  them - the dispenser skips live claims:
  ```
  python scripts\25-claim.py claim 0xADDR [0xADDR...] --agent <AgentDir> --ttl-min 240
  python scripts\25-claim.py list
  python scripts\25-claim.py release 0xADDR --agent <AgentDir>
  ```
  Claims live in `claims\claims.csv` (local coordination file, not committed) and
  expire automatically, so a crashed agent cannot block a function forever.
  To coordinate **across machines**, add `--repo <your clone of this repo>`: claims
  are then kept in the tracked `claims-registry\claims.csv`, pulled before every
  operation and committed+pushed after it. If the push is rejected another agent
  claimed first - rerun and you will either get the function or be refused.

### 5.2 Pre-decompile the whole slice (controller does this ONCE per slice)
```
powershell -NoProfile -ExecutionPolicy Bypass -File scripts\11b-ghidra-run-locked.ps1 DecompileBatch.java <addrs.txt> 2>&1 | Out-File -FilePath <decompile.log> -Encoding utf8
```
Do not run Ghidra per function; only for extra addresses (callees, globals) you
need mid-solve. The lock exists because the machine is shared - never bypass it.

### 5.3 Per function (smallest first)
1. Read the function's block in `decompile.log` (`=== <addr> size=...` ... `===END 0x<addr>`).
2. Search `library\` for the shape (`Select-String -Path library\* -Pattern ... -Recurse`).
3. Write `cpp\<addr>_<name>.cpp` using `src\practice\_template.cpp` as the template:
   real names, named fields, `// src:` provenance, no Q1-Q14 violations.
4. Lint: `python checker\ddscheck.py lint <file>` (must print LINT OK).
5. Extract original bytes:
   `python scripts\12-extract-func-bytes.py "F:\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe" <addr> <size> obj\<addr>.orig.bin`
6. Compile (primary toolchain; run inside a cmd that loads vcvars64):
   ```
   cmd /c ""C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 && cl /nologo /O2 /GS- /c /Fo"<abs obj>" "<abs cpp>""
   ```
   If PowerShell quoting fights you, wrap the same vcvars+cl commands in a small
   `.bat` file and run that - identical flags.
7. Extract `.text$mn` from the .obj to `<addr>.cand.bin`:
   ```
   python -c "import struct,sys; d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<H',d,2)[0]; o=struct.unpack_from('<H',d,16)[0]; s=20+o
   for i in range(n):
     h=s+i*40; name=d[h:h+8].rstrip(b'\x00').decode(errors='replace'); raw=struct.unpack_from('<I',d,h+20)[0]; sz=struct.unpack_from('<I',d,h+16)[0]
     if name.startswith('.text'): open(sys.argv[2],'wb').write(d[raw:raw+sz]); print('extracted',name,sz)" <obj> <cand.bin>
   ```
8. Compare: `python checker\ddscheck.py compare <orig> <cand>`
9. Record one row in `results.csv` (columns: `addr,size,name,class,status,byte_match,solver,model,orig_hex,cand_hex,first_diff,cause,notes`):
   - `class` is **required** - the function's category (e.g. `practice`, `engine`, `game`, `utility`, `unknown`). Empty is not allowed.
   - `verified` ONLY on `MATCH (exact bytes)`; `byte_match=yes`.
   - Semantic rows: `verified`, `byte_match=no`, notes MUST start with `SEMANTIC: `
     and end with `tools=...` - the merge gate checks the prefix.
   - Else `failed` with the real category (mismatch / compile_error / lint_refused /
     unknown_signature), first diff and suspected cause.
   - `solver` = credited human (Nuhhder), `model` = model that did the work.
10. Iterate on the C++ if the mismatch looks fixable (max ~5 attempts), then move on.

### 5.4 When bytes cannot match (relocation-only)
An unlinked COFF object stores 0 in every rel32/rip-relative field, so functions with
calls, tail jumps, IAT calls or global references can never byte-match raw. Use
`SEMANTIC_PROTOCOL.md`:
1. `python scripts\13-emulate-func.py "<exe>" <addr> 8` - maps the real PE at its VAs
   in Unicorn, runs the function, prints rax/xmm0/writes/at_rax per case.
2. `python scripts\21-relocated-match.py` - patches COFF relocations to the true
   target VAs and compares every byte (RELOCATED_MATCH means all bytes equal).
3. Write a harness that reproduces the same cases, or an in-image differential that
   runs original and patched candidate in the same emulator, comparing registers,
   buffer writes and callee-visible arguments. 8/8 equal => SEMANTIC VERIFIED.
4. Record `verified`, `byte_match=no`, notes starting `SEMANTIC: ...` with the setup,
   cases and result; `tools=` last.

### 5.5 End-to-end contributor flow (get a function -> submit matches)

1. Build your own pool from your own game install (section 4): Ghidra project +
   `inventory\candidates-open.csv`.
2. Claim what you will work on (the dispenser skips live claims):
   `python scripts\25-claim.py claim 0xADDR [0xADDR...] --agent <your-name>`
3. Get a slice: `powershell -File scripts\14-next-slice.ps1 <your-name> addrs.txt results.csv`
4. Pre-decompile the slice once with the locked runner (5.2).
5. Solve each function (5.3, or 5.4 for relocation-only ones) and append its row
   to `results.csv`.
6. Release your claims: `python scripts\25-claim.py release 0xADDR --agent <your-name>`
7. Run the gate on your workspace:
   `python checker\merge_results.py --root <your-workspace> --dry-run`
   It must show your rows as added, never as skipped.
8. Submit a pull request with your `cpp\` files and `results.csv` - do **not**
   edit `tracker\` by hand. A maintainer runs the gate plus
   `checker\confirm_match.py` (independent re-derivation from the pristine exe)
   before the rows count.

---

## 6. Merge gate, tracker and dashboard

- `tracker\functions.csv` is the official record. **Agents never edit it** - only
  `checker\merge_results.py` does, from `results*.csv` files.
- `python checker\merge_results.py [--dry-run]`:
  - verified + (`byte_match=yes` or notes starting `SEMANTIC`) -> tracker
    (`verified` / `verified_semantic`);
  - failed rows -> `tracker\failures.csv` (append-only, deduped);
  - anything else is skipped and counted.
- `python checker\confirm_match.py` independently re-derives original bytes from the
  pristine exe and re-checks merged rows.
- `python checker\dashboard.py` writes `dashboard.html` (local only; do not publish
  it). Numeric columns right-aligned, timestamps `YYYY-MM-DD HH:MM` 24h.
- `python checker\tracker.py` provides tracker get/set gates (a row cannot be set to
  `verified` without `semantic_test` or `byte_match`).
- Status ladder (`checker\STANDARDS.md`): `unidentified -> identified -> decompiled ->
  reconstructed -> verified`, plus the separate `verified_semantic` tier.

Tracker columns: `address,name,provenance,class,unit,flags,size,status,byte_match,
semantic_test,second_build,standards_version,attempts,last_checked,solver,model,notes`.

Standards version: **DDS-2026-12-14.1** (adopts f4decomp public standards 2026-12-14.2,
Q1-Q14). Read `checker\STANDARDS.md` - it is binding. Highlights: no codegen steering,
no inline asm, no decompiler leftovers, named fields, shared types, real names with
provenance, clean comments (no local paths/model names), builds clean, third-party
code vendored, second-build cross-check flagged, shaping declared with `// Q14:`.

---

## 7. Compiler-flag matrix (when /O2 /GS- is not enough)

| Shape | Flags | Notes |
|---|---|---|
| Default | `/O2 /GS-` | primary |
| Original built unoptimized | `/Od` | home-store forms, ICU dtor/ctors |
| Stack-probe (`__chkstk`) entry | `/O2 /GS- /Gs0` | reproduces `mov eax,0x28; call __chkstk; sub rsp,rax` |
| Float compares / NaN-tolerant branches | `/fp:fast` | `/fp:precise` adds `jp` |
| Framed call kept by original | `/O1` | `/O2` tail-collapses some calls |
| Kept-alive locals | `/Ob0`, `/Oy-` | only when evidence demands |
| Missing header/feature | VS2022 `cl144` | record `compiler=14.44` in the row |

Changing flags for a unit requires a note citing the byte-match evidence
(rule Q8). Never use `_ReadWriteBarrier`, `#pragma optimize/intrinsic`, volatile on
locals or `__declspec(noinline)` to steer codegen (Q1).

---

## 8. Known failure classes (record honestly, don't fake)

- **Relocation-only**: raw .obj can never match - use relocated-match + semantic.
- **Linker delay-load stubs / unwind / CRT glue**: filtered by `skip-addresses.txt`.
- **Entry fragments**: Ghidra gives a fragment; the real body is elsewhere - note it
  and skip or solve the full body with extra Ghidra.
- **Codegen differences**: original toolchain (older MSVC/LTCG) emitted something
  cl141/cl144 cannot; probe several source spellings and flags, then record failed.
- **Custom ABI / hand asm** (AES-NI, PhysX): cite the engine/third-party source
  instead of reconstructing; record failed if not drop-in.
- **Oracle blocked**: callee crashes under emulation - hook/stub the callee and
  compare at its entry; if impossible, record failed(blocked).

---

## 9. Library

`library\README.md` indexes notes by topic (patterns, compiler notes, provenance,
tooling). Before solving: search it for the shape. After solving: add a short,
factual note with the address as evidence if you learned something reusable.
Keep private/unknown type names flagged as Q5 debt until headers are shared.

---

## 10. Working with several solver agents

- Max 5 solvers + 1 verifier; max 2 solvers per model (a checker does not count).
- Task sizing per model follows `library\tooling\model-roster-policy.md`: small/weak
  models get 1-3 functions (prefer <= 32 B), Inkling-2-mini gets exactly ONE function
  (up to 100 B), Muse/SubQ can take a 12-function small-function slice.
- A session with no workspace file writes for 15 minutes is stopped by the checkup
  watchdog - it is stuck, even if it still reports token activity.
- Keep slots filled: on completion merge the results, then refill with the next slice.
- Fresh session per task; close finished ones (avoid context stacking).
- If a model hits a free-usage limit, replace it with another free model that works.
- A verifier audits merged rows independently in rounds (byte and semantic).
- `scripts\19-monitor-subagents.ps1` prints a workspace snapshot (ACTIVE/IDLE/STALE,
  verified/failed counts, last activity). `scripts\20-solver-check.py` adds per-session
  token/context and STUCK detection from the local opencode DB.
- Coordination with other apps (e.g. Freebuff) goes through the `handoff\` folder;
  their results are merged through the same gate.
- Small local models (e.g. LM Studio, OpenAI-compatible server on localhost:1234):
  give them exactly ONE function, a fully self-contained prompt (function text,
  address, size, original bytes, workspace paths, build command) and a prepared
  workspace - they have little context. See the `local-1` workflow used earlier.

---

## 11. Troubleshooting

- `cl` not found: always run it through `vcvars64.bat` (see 5.3 step 6).
- PowerShell quoting of `cmd /c ""...""` fails: put the same commands in a `.bat`.
- Redirected logs come out UTF-16: use `Out-File -Encoding utf8` (or `cmd` redirection).
- Ghidra "lock timeout": a stale `F:\dds-decomp\.ghidra-lock` directory from a crashed
  run. Confirm no `java` process exists, then remove the stale lock.
- Oracle crashes in a callee: that is expected - hook/stub the callee, or verify
  with an in-image differential.
- `.obj` has no `.text$mn`: check section names (`dumpbin /headers`), pick the section
  that holds your function (`.text$di`, `.text$x` for functionlets, etc.).
- Merge skips a row: notes must start with `SEMANTIC` when `byte_match=no`;
  `scripts\16-prefix-semantic.py` reorders `tools=... SEMANTIC: ...` notes.
- Tracker refuses a status: fill `semantic_test` or `byte_match` evidence first.

---

## 12. Reference documents

- `SOLVE_PROTOCOL.md` - per-function workflow (this file's section 5 in detail).
- `SEMANTIC_PROTOCOL.md` - oracle differential protocol.
- `checker\STANDARDS.md` - Q1-Q14, status ladder, do-not-use list.
- `library\README.md` - vault index.
- `README.md` - what the repository contains.
