<#
.SYNOPSIS
  PLAN-ONLY unless -Execute is given. When executed (later, on purpose), this
  unpacks the staged portable tools from C:\dds-root\dds-decomp\downloads into
  C:\dds-root\dds-decomp\tools\<tool>\. It never runs the tools and never installs
  system-wide software (no UE editor, no VS, no PATH changes).
.EXAMPLE
  powershell -File scripts\02-install-tools.ps1              # dry-run plan
  powershell -File scripts\02-install-tools.ps1 -Execute     # actual unpack (later)
#>
param([switch]$Execute)
$ErrorActionPreference = "Stop"
$src = "C:\dds-root\dds-decomp\downloads"
$dst = "C:\dds-root\dds-decomp\tools"
$plan = @(
  @{zip="ghidra_12.2_PUBLIC_20261016.zip"; to="ghidra-12.2"; note="portable; launch later via ghidraRun.bat (needs supported JDK)"},
  @{zip="FModel.zip";                     to="fmodel";      note="portable; FModel.exe"},
  @{exe="UAssetGUI.exe";                  to="uassetgui";   note="single exe; copy as-is"},
  @{rar="UnrealModLoader_V2.2.1.rar";     to="unrealmodloader"; note="needs 7z to extract; LATER testing stage only"}
)
"=== INSTALL PLAN (Execute=$Execute) ==="
foreach ($p in $plan) {
  $kind = if ($p.zip) {"zip"} elseif ($p.exe) {"exe"} else {"rar"}
  "{0,-8} -> {1}\{2}   [{3}]" -f $kind, $dst, $p.to, $p.note
}
if (-not $Execute) {
  "`nDry-run only. Nothing unpacked. Re-run with -Execute when ready."
  return
}
foreach ($p in $plan) {
  $target = Join-Path $dst $p.to
  New-Item -ItemType Directory -Force -Path $target | Out-Null
  if ($p.zip) {
    $z = Join-Path $src $p.zip
    if (-not (Test-Path $z)) { throw "missing staged archive: $z (run 01-download-tools.ps1)" }
    Expand-Archive -Path $z -DestinationPath $target -Force
    "unpacked $($p.zip) -> $target"
  } elseif ($p.exe) {
    Copy-Item (Join-Path $src $p.exe) (Join-Path $target $p.exe) -Force
    "copied $($p.exe) -> $target"
  } else {
    $r = Join-Path $src $p.rar
    $sevenz = (Get-Command 7z -ErrorAction SilentlyContinue).Source
    if (-not $sevenz) { "SKIP $($p.rar): 7z not found on PATH - install 7-Zip later or extract manually"; continue }
    & $sevenz x -y $r -o"$target" | Out-Null
    "extracted $($p.rar) -> $target"
  }
}
"Done. Tools are unpacked but have NOT been run. First launches are separate, deliberate steps."
