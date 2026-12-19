<#
.SYNOPSIS
  Read-only preflight for the DDS1 decompilation setup. Changes nothing.
.EXAMPLE
  powershell -File scripts\00-preflight.ps1
#>
$ErrorActionPreference = "Continue"
"=== DDS1 DECOMP PREFLIGHT (read-only) ==="
$sw = [Diagnostics.Stopwatch]::StartNew()

# Disk
Get-PSDrive C,F -ErrorAction SilentlyContinue | ForEach-Object {
  "{0}: free={1}GB used={2}GB" -f $_.Name, [math]::Round($_.Free/1GB,1), [math]::Round($_.Used/1GB,1)
}
"NOTE: C: is tight for an 11.4GB game + extraction. Staging root default: C:\dds-root\dds-decomp"

# Game download state (never touch while downloading)
$manifest = "C:\Program Files (x86)\Steam\steamapps\appmanifest_682990.acf"
if (Test-Path $manifest) {
  "--- appmanifest_682990.acf ---"
  Get-Content $manifest | Select-String "StateFlags|buildid|BytesToDownload|BytesDownloaded|BytesToStage|SizeOnDisk|TargetBuildID"
  $staging = "C:\Program Files (x86)\Steam\steamapps\downloading\682990"
  if (Test-Path $staging) { "STATUS: STILL DOWNLOADING/STAGING ($staging) - do not read game files there" }
} else { "STATUS: no appmanifest found (game not queued?)" }
$install = "C:\Program Files (x86)\Steam\steamapps\common\DrugDealerSimulator"
$n = @(Get-ChildItem $install -Recurse -File -ErrorAction SilentlyContinue).Count
"Installed files under common\DrugDealerSimulator: $n"

# Runtimes / tools already present
"`n--- runtimes ---"
foreach ($c in @("git","python","dotnet","java","strings","7z","cmake")) {
  try { "{0} -> {1}" -f $c, (Get-Command $c -ErrorAction Stop).Source } catch { "{0} -> MISSING" -f $c }
}
try { "java: " + ((java -version 2>&1)[0]) } catch {}
try { dotnet --list-sdks } catch {}

"`n--- staged downloads (C:\dds-root\dds-decomp\downloads) ---"
$dl = "C:\dds-root\dds-decomp\downloads"
if (Test-Path $dl) { Get-ChildItem $dl -File | ForEach-Object { "{0}  {1} bytes" -f $_.Name, $_.Length } } else { "(none yet - run scripts\01-download-tools.ps1)" }

"`n--- installed portable tools (C:\dds-root\dds-decomp\tools) ---"
$tl = "C:\dds-root\dds-decomp\tools"
if (Test-Path $tl) { Get-ChildItem $tl -ErrorAction SilentlyContinue | Select-Object -First 20 Name } else { "(none - installation has NOT been started, by design)" }

"`nelapsed: $([math]::Round($sw.Elapsed.TotalSeconds,1))s"
