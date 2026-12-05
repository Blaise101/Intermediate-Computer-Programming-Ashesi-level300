$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

Write-Host '=== UARMS STATIC PROJECT CHECK ===' -ForegroundColor Cyan
& (Join-Path $PSScriptRoot 'verify_project.ps1')
if ($LASTEXITCODE -and $LASTEXITCODE -ne 0) { throw 'Static project verification failed.' }

Write-Host ''
Write-Host '=== UARMS LIVE DATABASE CHECK ===' -ForegroundColor Cyan
& (Join-Path $PSScriptRoot 'test_odbc_connection.ps1')
if ($LASTEXITCODE -and $LASTEXITCODE -ne 0) { throw 'ODBC/database preflight failed.' }

Write-Host ''
Write-Host 'PRE-FLIGHT PASSED.' -ForegroundColor Green
Write-Host 'Next: open VisualStudioProject/UARMS.sln, rebuild Debug | x64, launch UARMS, complete Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md, then complete Documentation/ACCEPTANCE_TEST_PROCEDURE.md.'
Write-Host 'Static verification includes responsive layout source checks; it does not automate WinForms rendering/clicking or prove academic report correctness.' -ForegroundColor Yellow
