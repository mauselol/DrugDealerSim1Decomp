<#
.SYNOPSIS
  PREPARED ONLY - DO NOT RUN until the owner says "start solving functions".
  Creates the Ghidra project and imports an exe COPY with -noanalysis.
  Analysis itself (the actual function work) is a separate, later step.
.EXAMPLE (future, on go-ahead)
  powershell -File scripts\10-ghidra-prep.ps1
#>
$ErrorActionPreference = "Stop"
$gh = "C:\dds-root\dds-decomp\tools\ghidra-12.2\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat"
$projLoc = "C:\dds-root\dds-decomp\ghidra-projects"
$projName = "DDS1_21247724"
$exeCopy = "C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe"
$expectedSha = "304A6BCFA9D9CBA5AC706618483EEB844FCEF5A0FDFE76BE91727C58F559AE17"
if ((Get-FileHash $exeCopy -Algorithm SHA256).Hash -ne $expectedSha) { throw "exe copy hash != inventory hash - abort (wrong build?)" }
# Never overwrite an existing project (it may hold hours of analysis)
if (Test-Path (Join-Path $projLoc "$projName.gpr")) { "Project $projName already exists - skipping import (nothing overwritten)."; exit 0 }
New-Item -ItemType Directory -Force $projLoc | Out-Null
"importing (no analysis) $exeCopy into $projLoc\$projName ..."
& $gh $projLoc $projName -import $exeCopy -noanalysis
"Done. Project ready. Analysis remains a separate go-ahead step."
