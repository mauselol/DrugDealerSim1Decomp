<#
.SYNOPSIS
  Hand out the next non-overlapping slice from the open pool.
  Pool: C:\dds-root\dds-decomp\inventory\candidates-open.csv (already excludes solved).
  Two modes:
   - default (pointer mode): take the next $Count lines at the pointer, advance it.
   - band mode (-MinSize/-MaxSize): take $Count functions whose size is in the
     band, scanning from the pointer onwards WITHOUT losing skipped lines
     (taken lines are removed from the pool; the pointer is untouched).
.EXAMPLE
  powershell -File scripts\14-next-slice.ps1 roster-J addrs.txt results.csv
  powershell -File scripts\14-next-slice.ps1 roster-I addrs.txt results.csv -MinSize 64 -MaxSize 127 -Count 1
#>
param([Parameter(Mandatory=$true)][string]$AgentDir,
      [Parameter(Mandatory=$true)][string]$AddrsFile,
      [Parameter(Mandatory=$true)][string]$ResultsFile,
      [int]$Count = 12,
      [int]$MinSize = 0,
      [int]$MaxSize = 0)
$pool = "C:\dds-root\dds-decomp\inventory\candidates-open.csv"
$ptrFile = "C:\dds-root\dds-decomp\inventory\pool-pointer.txt"
$dir = "C:\dds-root\dds-decomp\subagents\$AgentDir"
New-Item -ItemType Directory -Force "$dir\cpp","$dir\obj" | Out-Null
New-Item -ItemType File -Force "$dir\.spawned" | Out-Null   # activity baseline for the watchdog
# Claimed functions (f4decomp-style claim registry, see scripts\25-claim.py)
$claimed = @{}
$claimFiles = @((Join-Path (Split-Path $PSScriptRoot -Parent) 'claims\claims.csv'),
                (Join-Path (Split-Path $PSScriptRoot -Parent) 'claims-registry\claims.csv'))
$nowIso = (Get-Date).ToUniversalTime().ToString('yyyy-MM-ddTHH:mm:ssZ')
foreach ($claimFile in $claimFiles) {
  if (Test-Path $claimFile) {
    Import-Csv $claimFile | Where-Object { $_.expires_at -gt $nowIso } | ForEach-Object { $claimed[$_.addr.ToLower()] = $_.agent }
  }
}
$lock = "C:\dds-root\dds-decomp\.pool-lock"
$deadline = (Get-Date).AddMinutes(5)
while (-not (New-Item -ItemType Directory -Path $lock -ErrorAction SilentlyContinue)) {
  if ((Get-Date) -gt $deadline) { throw "pool lock timeout" }
  Start-Sleep -Seconds 2
}
try {
  $lines = @(Get-Content $pool)
  $start = if (Test-Path $ptrFile) { [int](Get-Content $ptrFile) } else { 0 }
  if ($start -ge $lines.Count) { throw "pool exhausted ($($lines.Count)); regenerate with ListCandidates" }
  if ($MinSize -gt 0 -or $MaxSize -gt 0) {
    $hi = if ($MaxSize -gt 0) { $MaxSize } else { [int]::MaxValue }
    $lo = if ($MinSize -gt 0) { $MinSize } else { 0 }
    $picked = @(); $kept = @(); $taken = 0
    for ($k = 0; $k -lt $lines.Count; $k++) {
      $sz = [int](($lines[$k] -split ',')[1])
      if ($taken -lt $Count -and $k -ge $start -and $sz -ge $lo -and $sz -lt $hi -and -not $claimed.ContainsKey((($lines[$k] -split ',')[0]).ToLower())) {
        $picked += $lines[$k]; $taken++
      } else { $kept += $lines[$k] }
    }
    if ($taken -lt $Count) { throw "band $lo-$hi has only $taken matching functions after the pointer" }
    $kept | Set-Content $pool
    $slice = $picked
    "band mode: sizes [$lo,$hi), requested $Count, taken $taken, pointer untouched ($start)"
  } else {
    # skip linker-generated stubs and known non-function fragments
    $skipAddrs = @{}
    $skipFile = "C:\dds-root\dds-decomp\inventory\skip-addresses.txt"
    if (Test-Path $skipFile) { Get-Content $skipFile | ForEach-Object { $a = $_.Trim().ToLower(); if ($a) { $skipAddrs[$a] = $true } } }
    $slice = @(); $skip = 0; $k = $start
    while ($k -lt $lines.Count -and $slice.Count -lt $Count) {
      $line = $lines[$k]
      $isStub = (($line -split ',')[2]) -match '^(DelayLoad_|_guard_|__delayLoad|Unwind@|_TailMerge|__Cxx|_RTC)'
      $isSkip = $skipAddrs.ContainsKey((($line -split ',')[0]).ToLower())
      $isClaimed = $claimed.ContainsKey((($line -split ',')[0]).ToLower())
      if ($isStub -or $isSkip -or $isClaimed) { $skip++ } else { $slice += $line }
      $k++
    }
    if ($skip) { "skipped $skip linker-generated stub/fragment(s)" }
    if ($slice.Count -eq 0) { throw "pool exhausted after skipping stubs ($($lines.Count))" }
    Set-Content $ptrFile $k
    "pointer mode: indices $start..$($k-1) -> $($slice.Count) real functions"
  }
  $slice | ForEach-Object { ($_ -split ',')[0] } | Set-Content "$dir\$AddrsFile"
  "addr,size,name,class,status,byte_match,solver,model,orig_hex,cand_hex,first_diff,cause,notes" | Set-Content "$dir\$ResultsFile"
  "slice for $AgentDir ($AddrsFile): $($slice.Count) functions, first=$($slice[0])"
} finally {
  Remove-Item $lock -Recurse -Force -ErrorAction SilentlyContinue
}
