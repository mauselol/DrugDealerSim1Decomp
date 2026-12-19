# Bootstrap.py Internals

## What It Does (Step by Step)

> **Ghidra is optional.** The claim → solve → check loop never uses it. Pass
> `--skip-ghidra` on a PC that only solves functions - every phase except the
> Ghidra ones still works.

`bootstrap.py` runs these phases in order:

### 1. Prerequisites Check
- Python ≥ 3.12
- VS2017 Build Tools (MSVC 19.16.27054) at `C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat`
- Windows 10/11 x64 with PowerShell 7+

### 2. Directory Creation
```
C:\dds-root\dds-decomp\
├── tools\              # Ghidra, JDK downloads
├── ghidra-projects\    # Ghidra project (DDS1_21247724)
├── inventory\          # pak-index.csv, reflection.jsonl, etc.
├── work\exe-copy\      # EXE copy (hash-pinned)
├── subagents\          # Solver workspaces
├── extracted\          # UAsset extractions
└── backups\            # Backup copies
```

### 3. Python Dependencies
```bash
pip install pefile lief unicorn capstone ghapi
```

### 4. Tool Downloads (if missing)
- **Ghidra 12.2** → `C:\dds-root\dds-decomp\tools\ghidra\ghidra_12.2_PUBLIC`
- **JDK 25** → `C:\dds-root\dds-decomp\tools\jdk`

### 5. EXE Verification
- Copies Steam EXE to `C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe`
- Verifies SHA256: `304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17`

### 6. Pak Inventory (scripts 03-07)
- Reads `DrugDealerSimulator-WindowsNoEditor.pak` (35,955 files)
- Generates: `pak-index.csv`, `pak-index-summary.json`, `inventory-*.json`

### 7. Ghidra Import & Analysis (scripts 10-11)
- `10-ghidra-prep.ps1`: Imports EXE into Ghidra project
- `11b-ghidra-run-locked.ps1`: Runs headless analysis (2-4 hours, 10G heap)
  - Serialized via `.ghidra-lock` directory
  - Uses `AnalyzeHeadless.java` for full auto-analysis

### 8. Reflection Export
- Runs `ExportReflection.java` in Ghidra → `inventory/reflection.jsonl` (98 classes)
- Runs `17-extract-reflection.py` on UAssetGUI JSON exports → adds 190 Blueprint classes
- Runs `22-gen-headers.py` → 288 C++ headers in `src/reconstructed/include/`

### 9. Function Pack Generation
- `generate_packs.py --all` → creates packs for all 4,389 tracker functions
- Function packs generated locally into `packs/main/` (bulk packs also published in the GitHub Release)

### 10. Health Check
- `doctor.py --ci` → verifies Python, compiler, EXE hash, tracker, build test

## Selective Re-run Flags

| Flag | Effect |
|------|--------|
| `--verify-only` | Only checks, doesn't install/modify |
| `--ci` | Minimal: compiler + packs only (skips Ghidra) |
| `--skip-ghidra` | Skips Ghidra install/prep/analysis (optional - not needed to claim/solve) |

## Resume After Failure

1. **Pak inventory failed**: Re-run `python scripts/bootstrap.py` (idempotent)
2. **Ghidra analysis failed**: Check `C:\dds-root\dds-decomp\.ghidra-lock` not stuck, remove if stale, re-run
3. **Reflection export OOM**: Increase JVM heap in `11b-ghidra-run-locked.ps1` (`GHIDRA_HEADLESS_MAXMEM`)
4. **Pack generation failed**: Re-run `python scripts/generate_packs.py --all`

## Key Paths

| Variable | Default | Override |
|----------|---------|----------|
| DDS_ROOT | `C:\dds-root\dds-decomp` | Set `DDS_ROOT` env var |
| EXE_PATH | `%DDS_ROOT%\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe` | — |
| GHIDRA_PROJECT | `%DDS_ROOT%\ghidra-projects\DDS1_21247724` | — |

## Timing Estimates

| Phase | Time |
|-------|------|
| Tool downloads | 5-15 min |
| Pak inventory | 2-5 min |
| Ghidra import | 2-5 min |
| Ghidra analysis | 2-4 hours |
| Reflection export | 1-2 min |
| Header generation | 30 sec |
| Pack generation | 10-20 min |
| **Total** | **~3-5 hours** (mostly Ghidra) |

Without Ghidra (`--skip-ghidra`): roughly 10-30 minutes - tool downloads and pak inventory dominate.

## Troubleshooting

| Error | Fix |
|-------|-----|
| `cl` not found | Run via `scripts/compile.bat` (handles vcvars) |
| PowerShell quoting fails | Use `scripts/compile.bat` directly |
| Ghidra lock timeout | Remove `C:\dds-root\dds-decomp\.ghidra-lock` |
| `.obj` has no `.text$mn` | Check `dumpbin /headers`; try `.text$di`, `.text$x` |
| Merge skips row | Notes must start with `SEMANTIC` when `byte_match=no` |
| Tracker refuses status | Fill `semantic_test` or `byte_match` evidence first |

## Environment Variables

```powershell
# Optional: change bulk data root
$env:DDS_ROOT = "D:\my-dds-decomp"

# Optional: GitHub token for claim.py --pr
$env:GITHUB_TOKEN = "ghp_..."
```