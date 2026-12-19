# Drug Dealer Simulator 1 (DDS1) — Decompilation Research Dossier

Compiled 2026-12-14 from live sources (Steam, PCGamingWiki, Steam Community guides,
Nexus Mods via Vortex extension, GitHub, ZenHAX). All claims below are traced to a
source; anything only inferred from the not-yet-finished download is marked UNVERIFIED.

> Legal/scope note (owner-confirmed 2026-12-14): private, educational, non-distributed
> reconstruction of a legally owned copy. Nothing will be published or shared — no
> extracted assets, keys, binaries, or ported DDS2 content leaves this machine.
> Keep originals pristine; work on copies (the UnrealModUnlocker patches the shipping
> exe in place, so it must never be pointed at the pristine install).

---

## 1. Identity

| Field | Value | Source |
|---|---|---|
| Title | Drug Dealer Simulator (DDS1, "the OG") | Steam app 682990 |
| Steam App ID | **682990** | store/API/appmanifest |
| Demo App ID | 1239190 | Steam store API |
| Developer | Byterunners (Byterunners Game Studio), lead Rafał Pęcherzewski | Wikipedia, Steam |
| Publisher | Movie Games S.A. (also listed: PlayWay) | Steam, PCGamingWiki |
| Release | 16 Apr 2020 (Windows) | Steam / Wikipedia |
| Later ports | Xbox, PS5 (20 Jun 2025), PS4 (6 Nov 2025, cross-gen) | Steam news API |
| Sequel | Drug Dealer Simulator 2 — 20 Jun 2024, app 1708850, co-op; Casino DLC app 3169480 | Steam |
| Price / reviews | $19.99; Very Positive ~84% (9,562 EN reviews); Metacritic 59 | Steam API |
| Achievements | 36 | Steam API |
| Languages | 13 UI languages, English full audio | Steam API |
| System req (min) | Win7 64-bit+, i5-2500, 8 GB RAM, GTX 780 / R7 260X, 15 GB disk | Steam API |

This machine's install (in progress at time of writing):

```
appmanifest_682990.acf : TargetBuildID 21247724, BytesToDownload 11,236,130,960,
                         BytesToStage 11,416,086,256, installdir DrugDealerSimulator
Steam root             : C:\Program Files (x86)\Steam
final install dir      : ...\steamapps\common\DrugDealerSimulator
staging (locked)       : ...\steamapps\downloading\682990
```

Record the TargetBuildID + exe hash in `inventory/` output before doing anything else.
Builds change behaviour: see §7 (Visual Update DRM, Controller beta engine bump).

## 2. Engine — Unreal Engine 4.21 (**CONFIRMED from binary, build 21247724**)

- UTF-16 strings in `DrugDealerSimulator-Win64-Shipping.exe` contain
  `++UE4+Release-4.21` and `++UE4+Release-4.21-CL-4753647`, plus build path
  `T:/Epic Games/UE_4.21/Engine/`. Huslaa's guide (2990418114) framing DDS modding
  as UE 4.21 is therefore correct for this build. (Other branches — Visual Update,
  Controller Beta Dec 2025 "newer engine version, old saves incompatible" — may
  differ; record per-branch if ever targeted.)
- Game module: `/Script/DrugDealerSimulator`. Notable plugins present in strings:
  **Rama Save System** (`/Script/RamaSaveSystem`, `URamaSaveComponent` — saves are
  Rama-serialized actors, not plain USaveGame; see §4), PhysXVehicles, Paper2D,
  DatasmithContent, AppleImageUtils. Third-party libs: PhysX3 VS2015, Steamworks
  SDK v139, OpenSSL 1.0.2h (VS2015) — the old OpenSSL explains the community
  `OPENSSL_ia32cap` crash workaround on newer Intel CPUs.
- PCGamingWiki: config `%LOCALAPPDATA%\DrugDealerSimulator\Saved\Config\WindowsNoEditor\`,
  `Engine.ini` tweaks `[/Script/Engine.Engine] bSmoothFrameRate=False` (uncap from
  62 fps) and `[/script/engine.localplayer] AspectRatioAxisConstraint=AspectRatio_MaintainYFOV`.
- Corroborating staging layout (Build 21247724 download):
  `Engine/Binaries/ThirdParty/PhysX3/Win64/VS2015/*.dll` (PhysX 3, VS2015 era = UE4.21-era),
  `NVIDIA/NvCloth`, `Ogg/Vorbis`, `Steamworks`, `Engine/Extras/Redist/en-us/UE4PrereqSetup_x64.exe`.
  No Chaos, no UE5 markers expected.

## 3. Install layout (from staging + Vortex extension)

```
DrugDealerSimulator.exe                                  (188,416 B root launcher stub)
DrugDealerSimulator/
  Binaries/Win64/
    DrugDealerSimulator-Win64-Shipping.exe               (~51 MB)
    steam_appid.txt                                      (6 B)
  Content/
    Paks/
      DrugDealerSimulator-WindowsNoEditor.pak            (~11.31 GB, single pak)
      LogicMods/                                         (created by mod tools; Blueprint logic mods)
    ... loose Content folders are where .uassetpatch mods/*.uasset overrides land
Engine/Binaries/ThirdParty/...  (PhysX3, Vorbis, Steamworks, NvCloth)
Engine/Extras/Redist/en-us/UE4PrereqSetup_x64.exe
```

User data (PCGamingWiki):

```
%LOCALAPPDATA%\DrugDealerSimulator\Saved\Config\WindowsNoEditor\   (Engine.ini etc.)
%LOCALAPPDATA%\DrugDealerSimulator\Saved\SaveGames\                (UE4 .sav saves)
```

Vortex extension `stellaris-lunae/DrugDealerSimulatorVortexSupport` (archived 2024-10-28)
confirms: game id `drugdealersimulator`, exe `DrugDealerSimulator.exe`, required file
`DrugDealerSimulator/Binaries/Win64/DrugDealerSimulator-Win64-Shipping.exe`,
mod path `DrugDealerSimulator/Content`, and warns most mods need the Unreal
Mod Loader/Unlocker (discord.gg/YA6Fk4ESrg).

## 4. How the game is put together (prior art)

- **Almost certainly Blueprint-heavy with a C++ base.** The whole public mod scene is
  (a) loose `.uasset` overrides of DataTables / Drugs / WorldControlers [sic] content,
  (b) cooked Blueprint `[ModName]_P.pak` LogicMods, (c) patch paks. That only works if
  gameplay logic is mostly Blueprint + DataTables, with native classes underneath.
  The "dummy Blueprint actor with the same name/path as a game element" trick in the
  DDS guide exists precisely to reference/override those Blueprint classes.
  => Decompilation strategy is therefore **extract + decompile Blueprints/DataTables
  first, native exe second** (see PLAN.md). Expect the exe to be mostly UE4.21 engine
  code + a comparatively thin native game module.
- Known content folders named in the guide: `Datatables`, `Drugs`, `WorldControlers`.
  Same-file mods conflict and must be manually merged; same-folder/different-file is fine.
- Mixing system is data-driven: Steam guide 2066249567 (Holyvision) says its values were
  extrapolated "using the information contained within the files for the game" — ingredient
  addiction/quality/overdose tables are in the pak (DataTables), not hard-coded native.
  Online mix calculator: shady-community.vercel.app (Monkie.dev). Huslaa's
  "Game stats and other important info" guide is the other key secondary source.
- Saves are UE4 serialized `USaveGame` objects in Saved/SaveGames (guide 2884277431
  "How to Manage Save Games" by v7). Treat .sav as UE4 package files: parse with
  UAssetGUI / custom struct reader once the save class layout is recovered from the pak.

## 5. Pak file & encryption status — **PLAINTEXT (confirmed, build 21247724)**

- Single main pak: `DrugDealerSimulator-WindowsNoEditor.pak` (11,311,036,255 B).
  Footer parsed (`scripts\05-pak-footer.py`): **pak version 7**, index at offset
  11,300,746,533 size 10,289,661, encryption GUID all-zero, encrypted-index flag 0.
- **Correction to the earlier ZenHAX-based assumption:** a ZenHAX thread (Aug 2024)
  asked for this game's AES key, but in build 21247724 the pak is **not encrypted**:
  the index is plaintext (35,955 entries parsed exactly, `scripts\07-pak-index-inventory.py`
  → `C:\dds-root\dds-decomp\inventory\pak-index.csv`) and file data is plain zlib
  (34,730 zlib / 1,225 stored, flags=0 for all; verified by decompressing
  `EngineMeshes/Humanoid.uasset` to a valid `.uasset`). No AES key, no Steamless
  needed for pak extraction. (The exe itself may still be SteamStub-wrapped —
  check sections/entropy before Ghidra; strings were readable raw.)
- Contents: 13,866 `.uasset` + 13,948 `.uexp` + 4,950 `.ubulk` + 82 `.umap`
  (persistent `theCity` + ~70 streaming sublevels, entryMap/mainMenu/playerApartment/
  underground…). Game files 32,308; Engine files 3,647. Uncompressed total ~19.9 GB.
- DataTables (35 tables in `Content/DataTables/`, 70 files with .uexp; more
  table-like assets exist elsewhere in the pak): DrugDatabase, NewDrugData,
  DrugDemandStruct, ItemDatabase, EquipmentDatabase (largest), HideoutDatabase,
  ShopDatabase, SaleAreaDatabase, ClientMeta, DialogueDatabase, MoneyLaunderingLevels,
  VillaDatabase, BalanceFlags, EddieLimitLevels/Boosters, LootPools, ExpoEvents, labs…
  This folder is the pilot extraction target.
- Readers: FModel (set UE4.21), UAssetGUI, UEViewer all expected to work directly.
  Our own index parser already inventories paths/sizes/compression without them.

## 6. Existing modding ecosystem (your decompilation head-start)

Nexus Mods hosts DDS1 mods (~187 listed in Google index, 2026); GitHub has almost
nothing first-party (4 scratch repos). The real hubs are Steam guides + Discord.

**Three mod types (Huslaa guide 2990418114, updated 4 Aug 2023; comments to Nov 2025):**

1. **.uasset / loose-Content mods** — patch exe with **UnrealModUnlockerBasic 0.34.1**
   (illusory.dev) pointed at `...\DrugDealerSimulator\Binaries\Win64\`, then drop the
   mod's `Content\...` folders (DataTables, Drugs, …) into `...\DrugDealerSimulator\Content\`.
2. **Patch mods** — pak named `DrugDealerSimulator-WindowsNoEditor_XX.pak` (`XX` = `P`
   or `Ab`) dropped straight into `Content\Paks\`. Limited count. No unlocker needed.
3. **Blueprint LogicMods (.pak)** — **UnrealModLoader v2.2.1** (RussellJerome/UnrealModLoader):
   copy `tools\AutoInjector\xinput1_3.dll` + `ModLoaderInfo.ini` into Win64, set
   `LoaderPath=<abs path>\UnrealEngineModLoader.dll`, install a per-game profile
   `DrugDealerSimulator-Win64-Shipping.profile` into `UnrealModLoader\Profiles\`,
   put mod paks in `Content\Paks\LogicMods\`, press **F1** in-game at the menu.
   Core/DLL mods were "coming soon" in the guide — check the modding Discord for current state.

**Critical build caveat (guide comments, Dec 2024):** the Aug 2024 Visual Update
re-introduced SteamStub DRM ("This game could be using SteamStub DRM, or the Unreal Mod
Unlocker doesn't support this title"); Huslaa: it needs the pre-visual build for the
unlocker, DRM was added, removed, then re-added. ⇒ Pin and record exactly which build
we decompile; the unlocker route may need Steamless first, or the pre-Visual build via
Steam branch rollback (check `steamdb` branches for 682990 once download finishes).

**Cheat tables exist** (FearLess Cheat Engine thread "Drug Dealer Simulator Cheat Table",
v3.1, Dec 2022; WeMod trainer; UnKnoWnCheaTs mini edit menu) — useful as a map of
native property offsets/names (money/pitcoin/reputation editors), i.e. leaked struct
layout intel for the SaveGame/player classes. Treat as hints, verify in binary.

**Key URLs:**
- Steam guides: DDS MODDING 2990418114 · Mixing/extrapolation 2066249567 ·
  Huslaa's Pak Mods 2990438734 · Manage Save Games 2884277431 ·
  Game stats (Huslaa, via app guide list) · FOV fix 2741394516
- Nexus: nexusmods.com/drugdealersimulator (user Huslaa: …/users/6092329)
- Tools: illusory.dev (UnrealModUnlockerBasic, resources.html) ·
  github.com/RussellJerome/UnrealModLoader · github.com/gildor2/UEViewer ·
  github.com/Dmgvol/GR_Guides (ReplacingModels.md)
- Discords: modding discord.gg/MfyFUucD9P · DDS discord.gg/PHkqKwG3RG ·
  Vortex-warning discord.gg/YA6Fk4ESrg · Unreal Engine Modding discord.gg/yh9DSTNJ2V
- Reference: PCGamingWiki "Drug Dealer Simulator" · Wikipedia DDS ·
  Byterunners FAQ byterunners.com/da-faq

Dead ends found: drugdealersimulator.wiki domain is now a gambling spam site;
drug-dealer-simulator.fandom.com 403s; web search API returned HTTP 402 (research done
via direct fetches + in-app browser Google instead).

## 7. Version history that affects decompilation

- 2020-04-16 launch (build lineage 1.x; cheat tables reference v1.2.19-era).
- Store page claims "SEVEN huge free updates" (new environments, labs, mansion, gangs…).
- 26 Aug 2024 **Visual Update** (external artists; Byterunners on DDS2): visual overhaul,
  SteamStub DRM re-added → broke UnrealModUnlockerBasic; mods needed updating/rollback.
- 2025: Xbox/PS5/PS4 ports; autosave-on-hideout-enter/exit (5-min cooldown) on consoles.
- 2025-11-28: Intel 11th/12th/13th+ CPU launch-crash workaround launch option.
- 2025-12-19: **Controller Update Beta** branch — "newer engine version… old saves
  incompatible". ⇒ At least two engine bases now exist. Default branch ≠ beta branch.
  Decide target branch BEFORE extracting (see PLAN.md question Q1).
- Publisher drama (2025): Movie Games' Schedule I investigation (Apr 2025, later
  "no lawsuit" clarification), Byterunners accusing Movie Games of withholding profits
  (PCGamesN, Sep–Oct 2025). Context only; may affect which rebuilds happen. Not technical.

## 8. Local machine state (2026-12-14)

- DDS1: **downloading** (TargetBuildID 21247724, ~11.24 GB to download / 11.42 GB to stage).
  Staging dir already contains the full file list in §3; pak/exe are locked by Steam
  until staging completes — do not read/copy them mid-download.
- Present tools: Git, Python 3.12, .NET SDK, JDK 25 (Adoptium), LLVM `strings`,
  **Steamless v3.1.0.5 (Desktop\Steamless.v3.1.0.5.-.by.atom0s)**.
- Absent (to fetch into git-ignored `tools/`): Ghidra, FModel, UAssetGUI, UE4.21 editor,
  UnrealModLoader, UnrealModUnlockerBasic, Cheat Engine (only if needed for dynamic intel).
  No Epic UE editor installed yet (Epic Games folder only has Bloons TD 6).

## 9. Open questions blocking the actual decompile (see PLAN.md)

Q1 Target build/branch: current default (21247724) vs Controller beta vs pre-Visual?
Q2 End goal: (a) readable reconstruction — UE4.21 project with decompiled Blueprints+
   DataTables regenerated, (b) asset/data extraction only, (c) native-first Ghidra
   decompile of the Shipping exe to C++, or (d) all layers?
Q3 May we patch the exe in place (UnrealModUnlockerBasic)? Recommended: NO — work on
   an exe copy; keep a pristine hash-verified original for diffing.
Q4 Scope floor: which subsystem first — mixing/recipes data, save format, AI/police,
   economy, or full class inventory from the pak index?
