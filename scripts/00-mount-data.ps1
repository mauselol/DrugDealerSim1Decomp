# 00-mount-data.ps1 - verify the bulk-data root.
# The F: alias is retired: all bulk data lives on C: at C:\dds-root\dds-decomp,
# and every script now references that path directly.
$root = 'C:\dds-root\dds-decomp'
if (Test-Path -LiteralPath $root) {
    Write-Host "$root OK"
} else {
    Write-Warning "$root missing"
}
