<#
.SYNOPSIS
  Serialized Ghidra headless runner: only ONE headless JVM at a time (shared
  15.5 GB machine). Agents call this instead of 11-ghidra-run.ps1 directly.
.EXAMPLE
  powershell -File scripts\11b-ghidra-run-locked.ps1 DecompileBatch.java C:\dds-root\dds-decomp\subagents\agent-1\addrs.txt
#>
param([Parameter(Mandatory=$true)][string]$PostScript,
      [string]$ScriptArg = "",
      [int]$LockTimeoutSec = 1800)
$lockDir = "C:\dds-root\dds-decomp\.ghidra-lock"
$deadline = (Get-Date).AddSeconds($LockTimeoutSec)
while (-not (New-Item -ItemType Directory -Path $lockDir -ErrorAction SilentlyContinue)) {
    if ((Get-Date) -gt $deadline) { throw "ghidra lock timeout ($LockTimeoutSec s)" }
    Start-Sleep -Seconds 5
}
try {
    $runner = "C:\drugdealersimdecomp\scripts\11-ghidra-run.ps1"
    $joined = if ($ScriptArg) { "$PostScript $ScriptArg" } else { $PostScript }
    & powershell -NoProfile -ExecutionPolicy Bypass -File $runner $joined
    exit $LASTEXITCODE
} finally {
    Remove-Item $lockDir -Recurse -Force -ErrorAction SilentlyContinue
}
