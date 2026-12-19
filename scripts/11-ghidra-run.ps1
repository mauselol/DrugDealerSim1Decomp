<#
.SYNOPSIS
  Run post-scripts against the ALREADY-ANALYZED DDS1 Ghidra project (no re-analysis).
.EXAMPLE
  powershell -File scripts\11-ghidra-run.ps1 ListSmallestFunctions.java
  powershell -File scripts\11-ghidra-run.ps1 "DecompileOne.java 0x140001000"
#>
param([Parameter(Mandatory=$true)][string]$PostScript,
      [string]$ProjLoc = "C:\dds-root\dds-decomp\ghidra-projects",
      [string]$ProjName = "DDS1_21247724",
      [string]$ProgName = "DrugDealerSimulator-Win64-Shipping.exe")
$gh = "C:\dds-root\dds-decomp\tools\ghidra-12.2\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat"
$env:GHIDRA_HEADLESS_MAXMEM = "10G"
$scriptPath = "C:\dds-root\dds-decomp\ghidra-scripts"
# Ghidra wants: -postScript <Script.java> <arg1> <arg2> ... as separate tokens.
$parts = $PostScript -split '\s+'
& $gh $ProjLoc $ProjName -process $ProgName -noanalysis `
    -postScript $parts -scriptPath $scriptPath -readOnly
