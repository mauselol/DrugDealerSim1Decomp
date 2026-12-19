# Solving functions — readiness & workflow

Status: **READY TO START (on owner's go-ahead). Nothing solved yet.**

## What's ready
- [x] Pristine install inventoried (build 21247724, exe SHA-256 in SETUP.md)
- [x] Exe copy in `C:\dds-root\dds-decomp\work\exe-copy\` (hash-identical to pristine)
- [x] Pak index fully parsed: `C:\dds-root\dds-decomp\inventory\pak-index.csv` (35,955 files)
- [x] All 35 DataTables in `Content/DataTables/` extracted+verified (70 files:
      35×(.uasset+.uexp) → `C:\dds-root\dds-decomp\extracted\…\DataTables\`)
- [x] Tools unpacked + smoke-tested: Ghidra 12.2 (JDK 25 OK), FModel, UAssetGUI
- [x] `ddscheck.py` Q1–Q14 lint (STANDARDS.md DDS-2026-12-14.1) + tracker with
      verified-gate (`tracker/functions.csv`, `failures.csv`) — see TRACKING.md
- [x] Ghidra prep script ready (`scripts\10-ghidra-prep.ps1`, NOT run)
- [x] Saves backed up → `C:\dds-root\dds-decomp\backups\Saved-20261214-prework`
- [ ] User steps remaining: set Steam DDS1 updates to manual (RISKS.md)

## Per-function loop (when solving starts)
1. **Pick from evidence, not curiosity:** reflection (pak) > RTTI/strings >
   UE4.21 source > DDS2 twin > community hint. Pilot order: pure DataTable/
   mixing helpers first, then stateful systems.
2. **Register:** `tracker.py add <addr> <name> <provenance> --class <C> --unit <U>`
   (address from Ghidra after analysis; name/provenance from pack evidence).
3. **Read original:** Ghidra decompile (native) or UAssetGUI/FModel export
   (Blueprint graph) — account every basic block / graph pin.
4. **Write candidate** in the reconstructed tree style: real names, named
   fields at real offsets, `// src: <provenance>` tag, no Q1–Q14 violations.
5. **Gate:** `ddscheck.py lint <file> --tracker tracker/functions.csv` →
   compile (UE project leg) → `ddscheck.py compare` (native byte check, bonus) →
   differential semantic test vs original oracle.
6. **Record:** success → `tracker.py set ... status=verified --semantic "..."`;
   failure → `tracker.py fail ... <category> --diff ... --cause ...` (always).
7. **Review:** `tracker.py stats` each session; debt (FUN_/Q5/Q14) only shrinks
   via real provenance/header work.

## First targets when started (in order)
1. DataTable row getters / mixing-formula helpers feeding `NewDrugData` fields
   (addictiveness, toxicity, strength…) — cross-check vs Holyvision values.
2. `DrugDemandStruct` consumers (demand/availability).
3. Rama Save property (de)serialisation helpers for the save pilot.
Engine functions are **cited from UE4.21 source, never decompiled** — Ghidra
effort goes only to functions absent from the engine tree (custom module).
