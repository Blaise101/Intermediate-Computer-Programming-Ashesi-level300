$ErrorActionPreference = 'Stop'
$solution = Join-Path (Split-Path -Parent $PSScriptRoot) 'VisualStudioProject/UARMS.sln'
if (-not (Test-Path $solution)) { throw "Solution not found: $solution" }

$msbuildPath = $null
$command = Get-Command msbuild.exe -ErrorAction SilentlyContinue
if ($command) { $msbuildPath = $command.Source }
if (-not $msbuildPath) {
  $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
  if (Test-Path $vswhere) {
    $install = & $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -property installationPath
    $candidate = Join-Path $install 'MSBuild/Current/Bin/MSBuild.exe'
    if (Test-Path $candidate) { $msbuildPath = $candidate }
  }
}
if (-not $msbuildPath) { throw 'MSBuild was not found. Open a Visual Studio 2022 Developer PowerShell and run this script again.' }

foreach ($configuration in @('Debug','Release')) {
  Write-Host "Building $configuration | x64 ..." -ForegroundColor Cyan
  & $msbuildPath $solution /m /t:Rebuild "/p:Configuration=$configuration" /p:Platform=x64 /verbosity:minimal
  if ($LASTEXITCODE -ne 0) { throw "MSBuild failed for $configuration x64 with exit code $LASTEXITCODE" }
}
Write-Host 'Both Debug and Release x64 builds completed successfully.' -ForegroundColor Green
