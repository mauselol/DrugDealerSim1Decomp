# Environment audit (2026-12-14, this machine)

Snapshot from live checks. Re-run `scripts\00-preflight.ps1` for refreshes.

## Machine
- OS: Windows 11 Home, build 26300 (very new — UE4.21-era tooling predates it; expect friction, prefer patched/4.27 routes for the editor, see RISKS.md)
- CPU: Intel Core Ultra 7 155H · RAM: 15.5 GB · GPU: Intel Arc integrated (+ MuMu virtual display)
- Disk: C: 12.4 GB free (game needs ~11.4 GB — tight), F: 58.3 GB free (all bulk work routed here)

## Present ✅
- Steam + DDS1 downloading (TargetBuildID 21247724, staging)
- Git 2.56 · Python 3.12 (+ Capstone 5.0.7) · .NET SDK 8.0.427 + runtimes 6/8/9/10 (desktop too)
- JDK Temurin 25.0.5.1 (only JDK)
- VS2022 BuildTools with MSVC 14.44 under `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools` (~1.6 GB; note: `vswhere` reports no registered instance — treat compile capability as UNVERIFIED until a test build runs)
- Windows SDKs 10.0.19041 + 10.0.22621
- Steamless v3.1.0.5 (Desktop), LLVM `strings` on PATH

## Missing / not yet ❌
- UE editor: Epic Launcher absent, no UE_4.21/4.27 installed (decision pending, multi-GB, your go-ahead)
- Ghidra/FModel/UAssetGUI: staged-download in progress to `C:\dds-root\dds-decomp\downloads\`, not extracted/run (by design)
- 7-Zip (needed only to unpack the .rar UnrealModLoader later), pefile (optional Python helper), CMake/Ninja (not needed — UE has its own build scripts)

## Implications
- 15.5 GB RAM is workable for pak browsing/Ghidra on a 51 MB exe, tight for a UE editor with an 11 GB pak loaded — close other apps during editor work; long-term a RAM upgrade is the single best hardware improvement.
- Integrated GPU: editor viewport will be slow-ish; all decompile tooling is CPU-only, unaffected.
- Unknown: Ghidra 12.2 ↔ JDK 25 support (verify at first launch; portable JDK 21 is the fallback — fetch only from Adoptium, only if the launch check fails).
