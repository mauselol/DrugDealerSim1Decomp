#!/usr/bin/env pwsh
# 19-monitor-subagents.ps1 - periodic progress snapshot of all subagent workspaces.
# Read-only scan of C:\dds-root\dds-decomp\subagents\*: per workspace -> verified/failed rows,
# models seen, last activity, and an ACTIVE / IDLE / STALE verdict.
# Appends one snapshot to C:\dds-root\dds-decomp\inventory\subagent-monitor.log and prints it.
$ErrorActionPreference = "Continue"
$root = "C:\dds-root\dds-decomp\subagents"
$log = "C:\dds-root\dds-decomp\inventory\subagent-monitor.log"
$now = Get-Date
$rows = @()
foreach ($dir in Get-ChildItem $root -Directory -ErrorAction SilentlyContinue) {
    $files = Get-ChildItem $dir.FullName -Recurse -File -ErrorAction SilentlyContinue
    if (-not $files) { continue }
    $last = ($files | Sort-Object LastWriteTime -Descending | Select-Object -First 1)
    $age = [math]::Round(($now - $last.LastWriteTime).TotalMinutes, 1)
    $ver = 0; $fail = 0; $models = @{}
    foreach ($rf in ($files | Where-Object Name -like "results*.csv")) {
        try { $rr = Import-Csv $rf.FullName -Encoding UTF8 } catch { continue }
        foreach ($r in $rr) {
            $st = ($r.status + "").Trim().ToLower()
            if ($st -eq "verified") { $ver++ } elseif ($st -eq "failed") { $fail++ }
            $m = ($r.model + "").Trim(); if ($m) { $models[$m] = 1 }
        }
    }
    $state = if ($age -le 5) { "ACTIVE" } elseif ($age -le 20) { "IDLE" } else { "STALE" }
    $rows += [pscustomobject]@{
        workspace = $dir.Name; state = $state; verified = $ver; failed = $fail
        models = (($models.Keys | Sort-Object) -join "; "); last_activity = $last.LastWriteTime.ToString("HH:mm:ss"); min_ago = $age
    }
}
$stamp = $now.ToString("yyyy-MM-dd HH:mm:ss")
$table = $rows | Sort-Object state, workspace | Format-Table -AutoSize | Out-String -Width 220
$active = @($rows | Where-Object state -eq "ACTIVE").Count
$idle = @($rows | Where-Object state -eq "IDLE").Count
$stale = @($rows | Where-Object state -eq "STALE").Count
$summary = "[$stamp] workspaces=$($rows.Count) active=$active idle=$idle stale=$stale verified=$((($rows | Measure-Object verified -Sum).Sum)) failed=$((($rows | Measure-Object failed -Sum).Sum))"
Add-Content $log $summary
Add-Content $log $table
Write-Output $summary
Write-Output $table
