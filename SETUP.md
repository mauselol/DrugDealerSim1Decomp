# DDS1 decompilation — setup status

**Status: PREPARED, NOT INSTALLED.** (per instruction: set up everything to install,
do not start the installation yet)

## Layout

| Path | What |
|---|---|
| `C:\drugdealersimdecomp\` | Project docs + scripts (small; safe on tight C:) |
| `C:\dds-root\dds-decomp\downloads\` | Staged tool archives (downloaded + SHA-256 verified, nothing extracted/run) |
| `C:\dds-root\dds-decomp\tools\` | Empty — portable tools land here only when `02-install-tools.ps1 -Execute` is run |
| `C:\dds-root\dds-decomp\extracted\` | Future pak extraction output |
| `C:\dds-root\dds-decomp\ghidra-projects\` | Future Ghidra projects |
| `C:\dds-root\dds-decomp\inventory\` | `03-inventory-game.ps1` reports |

Why `F:`: `C:` had 12.5 GB free vs a ~11.4 GB game install. Keep bulk data off C:.

## Scripts

| Script | Effect | Run yet? |
|---|---|---|
| `scripts\00-preflight.ps1` | Read-only machine/game/tool status report | Safe to run anytime |
| `scripts\01-download-tools.ps1` | Downloads pinned archives from `tools\MANIFEST.json` to `C:\dds-root\dds-decomp\downloads\`, verifies SHA-256. **No extract/install/execute.** | Run once to stage |
| `scripts\02-install-tools.ps1` | Dry-run plan by default; with `-Execute` unpacks portable tools into `C:\dds-root\dds-decomp\tools\`. Never runs them, never installs system-wide. | **NOT run with -Execute** |
| `scripts\03-inventory-game.ps1` | Read-only inventory of finished install (exe SHA-256, pak size + head/footer hex, UE-version strings). Aborts while Steam staging exists. | Run after download completes |

## Pinned tools (official GitHub releases, digests in MANIFEST.json)

- Ghidra 12.2 — `ghidra_12.2_PUBLIC_20261016.zip` (570 MB)
- FModel nov-2026 — `FModel.zip` (21 MB) [.NET runtime present]
- UAssetGUI v1.1.0 — `UAssetGUI.exe` (13 MB) [.NET runtime present]
- UnrealModLoader v2.2.1 — `.rar` (0.5 MB, later testing stage only; needs 7-Zip)
- Already present: Steamless 3.1.0.5 (Desktop), VS2022 BuildTools, JDK 25, Python 3.12, Git, LLVM strings, .NET 6/8/9/10

## Deliberately NOT staged (decision/install step later)

- Unreal Engine editor (4.21 vs 4.27) — multi-GB, Epic account/launcher or source build; see RESEARCH.md Q1
- Cheat Engine / x64dbg — optional dynamic analysis only
- UnrealModUnlockerBasic — fetch from illusory.dev only if/when loose-uasset mod testing is approved; work on exe copies
- Per-game UnrealModLoader profile — community Drive file; fetch at testing stage

## Function checker (`checker/ddscheck.py` — scaffold, tested on dummies only)

Adapted from f4decomp's f4check model; see `checker/STANDARDS.md`. Commands:
`--check-image` (exe SHA-256 + pak size gate from inventory JSON), `lint`
(Ghidra leftovers / codegen steering / filler arrays refused; `FUN_` names,
raw offsets, missing `// src:` provenance flagged as debt), `tracker-init/add`
(one name = one address; status ladder identified→decompiled→reconstructed→verified),
`compare` (exact bytes, then Capstone normalized instruction diff + 0x100-region counts).
Self-tested 2026-12-14 on synthetic files; **not yet run against the game**
(needs finished download + inventory). Capstone is already available in Python 3.12.

## UE 4.21.2 source (added 2026-12-14)

- `C:\drugdealersimdecomp\UnrealEngine-4.21.2-release\` (93,366 files, 0.97 GB) from
  Epic's GitHub tag 4.21.2-release; `Engine/Build/Build.version` = Major 4, Minor 21,
  Patch 2, BranchName `++UE4+Release-4.21` (matches the game's `++UE4+Release-4.21-CL-4753647`).
  Private educational use only, per owner scope; never published.
- Use it to: recognize stock-engine functions (cite, don't decompile), get exact UE types,
  class layouts and call signatures for the reconstructed headers.

## Game inventory (done 2026-12-14, build 21247724)

- Installed & verified: exe SHA-256 `304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17`
  (51,041,864 B); pak 11,311,036,255 B, **v7, plaintext index + zlib data, no AES**.
- Engine confirmed **UE 4.21 CL-4753647**; saves via **Rama Save System** plugin.
- Reports: `C:\dds-root\dds-decomp\inventory\inventory-20261214-154534.json`,
  `pak-index.csv` (35,955 files), `pak-index-summary.json`, `utf16-strings.txt`.
- Smoke tests (2026-12-14): Ghidra headless OK on JDK 25 (usage printed, no JDK
  error); FModel launches (Directory Selector); UAssetGUI v1.1.0 launches.
  All closed after test — no config changed.
- Pilot extraction DONE via `scripts\08-extract-pak-files.py` (index blocks are
  entry-relative — fixed after first failed run, sizes now verified):
  `DrugDatabase`, `ItemDatabase`, `BalanceFlags` + structs `NewDrugData`,
  `DrugDemandStruct` → `C:\dds-root\dds-decomp\extracted\…\DataTables\`.
  `NewDrugData` (UserDefinedStruct) fields include: DrugName, addictiveness,
  toxicity, strength, humidity, isWet, mixStrengthening, BuyPrice,
  SalePriceAverage, availabilityMultiplier, DemandMultiplier, drugForm (enum),
  LevelUnlock, Min/MaxOrderQuantity, OrderRaiseRate, MixStringIDs,
  MixStringProportions, colloquialNames, StringID…
- Tool archives: **all staged + hash-verified** (`C:\dds-root\dds-decomp\downloads\`:
  Ghidra 12.2, FModel nov-2026, UAssetGUI v1.1.0 — SHA-256 matched manifest;
  UnrealModLoader v2.2.1 .rar staged, no published digest).
- Tools **unpacked** (`C:\dds-root\dds-decomp\tools\`: `ghidra-12.2\ghidra_12.2_PUBLIC\`
  with `ghidraRun.bat`, `fmodel\FModel.exe`, `uassetgui\UAssetGUI.exe`;
  UnrealModLoader skipped — no 7-Zip yet). **NOT run yet** — first launches
  remain a separate go-ahead step.

## Tracking, environment, risks (added 2026-12-14)

- `checker/tracker.py` + `tracker/functions.csv` + `tracker/failures.csv` —
  per-function matched/failed/debt tracking (status ladder, verified-gate,
  append-only failure log with category/cause). See `TRACKING.md`.
- `ENVIRONMENT.md` — installed-software audit (what you have / don't have).
- `RISKS.md` — impact register (build drift, disk, RAM, AV, editor route…).
- `checker/STANDARDS.md` — F4 Q1–Q14 adopted (DDS-2026-12-14.1) incl. the
  binding do-not-use list. Note: `ddscheck.py` lint rule-ID upgrade is still
  queued; tracker gates above are live now.

## To actually install later (your go-ahead required)

```powershell
powershell -File C:\drugdealersimdecomp\scripts\02-install-tools.ps1 -Execute
# then, after DDS1 download finishes:
powershell -File C:\drugdealersimdecomp\scripts\03-inventory-game.ps1
```
