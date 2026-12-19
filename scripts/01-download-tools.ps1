<#
.SYNOPSIS
  STAGE (download + hash-verify) the pinned portable tools in tools\MANIFEST.json
  into C:\dds-root\dds-decomp\downloads\. Does NOT extract, install, or execute anything.
  Idempotent: a file that already matches its pinned SHA-256 is skipped.
.EXAMPLE
  powershell -File scripts\01-download-tools.ps1
#>
$ErrorActionPreference = "Stop"
$root = Split-Path $PSScriptRoot -Parent
$manifest = Get-Content (Join-Path $root "tools\MANIFEST.json") -Raw | ConvertFrom-Json
$dest = "C:\dds-root\dds-decomp\downloads"
New-Item -ItemType Directory -Force -Path $dest, "C:\dds-root\dds-decomp\tools", "C:\dds-root\dds-decomp\extracted", "C:\dds-root\dds-decomp\ghidra-projects", "C:\dds-root\dds-decomp\inventory" | Out-Null
"Staging binaries to $dest (download only, no install/execution)"
foreach ($t in $manifest.tools) {
  $out = Join-Path $dest $t.file
  $need = $true
  if (Test-Path $out) {
    if ($t.sha256) {
      $h = (Get-FileHash $out -Algorithm SHA256).Hash.ToLower()
      if ($h -eq $t.sha256) { "SKIP (verified) $($t.file)"; $need = $false }
      else { "RE-DOWNLOAD (hash mismatch) $($t.file)"; Remove-Item $out -Force }
    } elseif ((Get-Item $out).Length -eq $t.size) { "SKIP (size ok, no digest published) $($t.file)"; $need = $false }
  }
  if ($need) {
    "DOWNLOAD $($t.id) $($t.version) <- $($t.url)"
    Invoke-WebRequest -Uri $t.url -OutFile $out -UseBasicParsing
  }
  if ($t.sha256) {
    $h = (Get-FileHash $out -Algorithm SHA256).Hash.ToLower()
    if ($h -ne $t.sha256) { throw "SHA256 MISMATCH for $($t.file): got $h want $($t.sha256)" }
    "OK sha256 verified $($t.file) ($( (Get-Item $out).Length) bytes)"
  } else {
    "OK staged (no published digest) $($t.file) ($( (Get-Item $out).Length) bytes)"
  }
}
"`nDONE. Archives staged in $dest. Nothing was extracted or run."
"Next (only on explicit go-ahead): scripts\02-install-tools.ps1 -Execute"
