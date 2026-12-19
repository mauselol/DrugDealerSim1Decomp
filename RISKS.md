# Impact register — everything that can affect this project

Reviewed 2026-12-14. Owner instruction: think of everything that can impact it.
Severity = damage to correctness/time if unhandled. All items have a mitigation
already in the setup unless marked TODO.

## Build / game-side risks
| Risk | Impact | Mitigation |
|---|---|---|
| **Steam auto-update changes build mid-project** (new exe/pak hash, broken tracker rows, AES key changes) | HIGH | Record buildid+hashes at inventory; set DDS1 Steam update behaviour to manual in Steam UI (Properties → Updates) — TODO (user, Steam UI). Tracker rows carry standards_version + notes can carry buildid. |
| **Wrong branch worked on** (default vs pre-Visual vs Controller Beta "newer engine, saves incompatible") | HIGH | `ddscheck --check-image` gate; inventory records TargetBuildID 21247724 before any work. |
| SteamStub DRM (re-added with Visual Update) blocks unlocker/AES scan | MED | Work on exe **copies** via Steamless; never the pristine install. Pre-Visual branch rollback exists as fallback (Steam beta branches). |
| Pak AES key is per-build | MED | Re-derive per build from that build's exe copy; key stays local-only (git-ignored), never in tracker/docs. |
| Intel CPU launch crash (devs shipped a launch-option fix Nov 2025; community OPENSSL_ia32cap workaround) | MED | This machine: Core Ultra 7 155H (not 11–13th gen, but unproven). If vanilla launch crashes: use the dev launch option first; env-var workaround second. Test launch at Phase 0. |
| Save incompatibility across branches/engine bumps | MED | Back up `%LOCALAPPDATA%\DrugDealerSimulator\Saved\` before any mod/branch test; saves treated as versioned artifacts. |
| Mods stale (pre-Visual) / intentionally changed values | MED | Mod data = hints only (Q9 provenance tiers); pristine pak is authority. |

## Machine / environment risks
| Risk | Impact | Mitigation |
|---|---|---|
| **C: disk nearly full** (12.4 GB free vs 11.4 GB game) | HIGH | All bulk data on F: (58 GB). TODO (user): free a few GB on C: or accept ~1 GB spare. Extraction never targets C:. |
| 15.5 GB RAM with 11 GB pak + editor | MED | Session discipline; FModel loads indexes not whole pak; editor phase may need RAM upgrade (best single hardware buy). |
| Integrated Intel Arc GPU | LOW | Decompile tooling is CPU-only; editor viewport slow but usable. |
| Windows 11 build 26300 (newer than UE4.21 era) | MED | Asset/decompile work unaffected; editor route decision (patched 4.21 source vs 4.27) accounts for it. |
| VS2022 BuildTools present but `vswhere` shows no registered instance | MED | Compile capability UNVERIFIED until a test compile; UE build scripts will surface it early. Repair/reinstall is a later go-ahead item. |
| Only JDK 25 installed; Ghidra 12.2 support unverified | LOW | First-launch check gate; portable Adoptium JDK 21 staged only if needed. |
| Missing 7-Zip / pefile | LOW | Needed only for later .rar unpacking / optional PE parsing; PowerShell + stdlib cover current phases. |
| Defender/AV quarantining RE tools (Ghidra, FModel, Steamless, injectors) | MED | Keep everything under `C:\dds-root\dds-decomp\`; add exclusions only deliberately (admin action, user's call). Never download tools outside the pinned manifest. |
| Power loss / crash during hash or extraction | LOW | All staging is re-runnable/idempotent (hash-skips verified files); pristine install untouched until copies made. |

## Process / correctness risks
| Risk | Impact | Mitigation |
|---|---|---|
| Calling a function "matched" on plausibility | HIGH | Tracker gate: `verified` requires semantic-test evidence or byte-match (Q7). Failure logging mandatory (`fail` command). |
| Wrong compiler flags pursuit (byte-matching BP-origin code) | MED | Standards ladder: semantic verification is the gate; byte-match is bonus. Flag-matrix discovery recorded per unit (Q8). |
| Compiler-generated F4-style scope explosion (whole UE engine is not our job) | HIGH | Engine functions are cited from UE4.21 source, never decompiled; Ghidra work targets custom game module only (identified by absence from engine source). |
| Scope creep to DDS2 porting before DDS1 verified | MED | Porting is a later phase (see RESEARCH.md); tracker stats reviewed per session. |
| Float/RNG-order subtleties in mixing/AI math | MED | Differential tests include edge cases + RNG call-order checks (TRACKING.md). |
| Scope/legal drift (distribution, leaked sources, unvetted tools) | HIGH | Owner-confirmed private/educational scope; do-not-use list in checker/STANDARDS.md; .gitignore excludes binaries/assets/keys. |

## Open TODOs (user/machine, not blockers for Phase 0–2)
1. Steam UI: set DDS1 update behaviour to manual after install settles.
2. Free space on C: (target ≥5 GB spare after install).
3. Decide F: backup (the whole `C:\dds-root\dds-decomp\` is the project — one disk failure = lost decompile; a second copy of tracker/docs is cheap, extracted assets are re-derivable from the pristine install).
4. UE editor route decision (4.21 source build vs 4.27) before the compile leg.
