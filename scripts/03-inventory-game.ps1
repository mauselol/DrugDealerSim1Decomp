<#
.SYNOPSIS
  READ-ONLY inventory of the finished DDS1 install. Refuses to run while Steam
  is still staging the download. Writes JSON+TXT reports to
  C:\dds-root\dds-decomp\inventory\ (and echoes a summary). Never copies or modifies
  game files; exe hashing and pak header/footer reads are read-only streams.
.EXAMPLE
  powershell -File scripts\03-inventory-game.ps1
#>
$ErrorActionPreference = "Stop"
$steamapps = "C:\Program Files (x86)\Steam\steamapps"
$manifest = Join-Path $steamapps "appmanifest_682990.acf"
$staging = Join-Path $steamapps "downloading\682990"
if ((Test-Path $staging) -and (Get-ChildItem $staging -Recurse -File -ErrorAction SilentlyContinue)) {
  throw "ABORT: Steam staging dir $staging still has files - download/install not finished. Re-run when appmanifest shows installed files."
}
$install = Join-Path $steamapps "common\DrugDealerSimulator"
if (-not (Test-Path $install)) { throw "ABORT: install dir not found: $install" }
$files = Get-ChildItem $install -Recurse -File
if ($files.Count -eq 0) { throw "ABORT: install dir is empty (download still in progress?)" }

$exeRel = "DrugDealerSimulator\Binaries\Win64\DrugDealerSimulator-Win64-Shipping.exe"
$pakRel = "DrugDealerSimulator\Content\Paks\DrugDealerSimulator-WindowsNoEditor.pak"
$exe = Join-Path $install $exeRel
$pak = Join-Path $install $pakRel
if (-not (Test-Path $exe)) { throw "ABORT: shipping exe missing: $exe" }
if (-not (Test-Path $pak)) { throw "ABORT: main pak missing: $pak" }

$report = [ordered]@{
  whenUtc = (Get-Date).ToUniversalTime().ToString("o")
  installDir = $install
  appmanifest = @{}
  files = @()
  exe = @{}
  pak = @{}
  engineStrings = @()
}
if (Test-Path $manifest) {
  Get-Content $manifest | ForEach-Object {
    if ($_ -match '"(\w+)"\s+"([^"]*)"') { $report.appmanifest[$matches[1]] = $matches[2] }
  }
}
$report.files = @($files | ForEach-Object {
  [ordered]@{ bytes = $_.Length; path = $_.FullName.Substring($install.Length) }
})
"Hashing exe (read-only, ~51MB)..."
$report.exe.path = $exeRel
$report.exe.bytes = (Get-Item $exe).Length
$report.exe.sha256 = (Get-FileHash $exe -Algorithm SHA256).Hash.ToLower()
$vi = (Get-Item $exe).VersionInfo
$report.exe.fileVersion = $vi.FileVersion; $report.exe.productVersion = $vi.ProductVersion

$report.pak.path = $pakRel
$report.pak.bytes = (Get-Item $pak).Length
$fs = [IO.File]::Open($pak, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::Read)
try {
  $head = New-Object byte[] 512; [void]$fs.Read($head, 0, 512)
  $report.pak.first512Hex = ($head | ForEach-Object { $_.ToString("X2") }) -join " "
  $null = $fs.Seek(-512, [IO.SeekOrigin]::End)
  $tail = New-Object byte[] 512; [void]$fs.Read($tail, 0, 512)
  $report.pak.last512Hex = ($tail | ForEach-Object { $_.ToString("X2") }) -join " "
} finally { $fs.Close() }

$strings = (Get-Command strings -ErrorAction SilentlyContinue).Source
if ($strings) {
  $patterns = @("UE4\+Release", "Unreal Engine", "4\.21", "4\.22", "4\.23", "4\.24", "4\.25", "4\.26", "4\.27", "EngineVersion", "VS20", "SteamStub", "PhysX")
  foreach ($pat in $patterns) {
    $hits = & $strings $exe | Select-String -Pattern $pat | Select-Object -First 8 | ForEach-Object { $_.Line.Trim() }
    if ($hits) { $report.engineStrings += @{ pattern = $pat; hits = @($hits) } }
  }
} else { $report.engineStrings = @(@{ note = "strings.exe not on PATH; UE version detection skipped" }) }

$outDir = "C:\dds-root\dds-decomp\inventory"
New-Item -ItemType Directory -Force -Path $outDir | Out-Null
$stamp = Get-Date -Format "yyyyMMdd-HHmmss"
$json = Join-Path $outDir "inventory-$stamp.json"
$report | ConvertTo-Json -Depth 6 | Out-File $json -Encoding utf8
"=== INVENTORY SUMMARY ==="
"exe sha256 : $($report.exe.sha256)"
"exe bytes  : $($report.exe.bytes)"
"pak bytes  : $($report.pak.bytes)"
"files      : $($report.files.Count)"
"buildid    : $($report.appmanifest['buildid'])  target: $($report.appmanifest['TargetBuildID'])"
foreach ($g in $report.engineStrings) { if ($g.pattern) { "string hit [$($g.pattern)]: $($g.hits -join ' | ')" } }
"Wrote $json"
