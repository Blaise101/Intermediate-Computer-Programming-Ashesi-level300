$ErrorActionPreference = 'Stop'

$projectRoot = Split-Path -Parent $PSScriptRoot
$configPath = Join-Path $projectRoot 'VisualStudioProject\UARMS\config\appsettings.ini'
if (-not (Test-Path $configPath)) { throw "Cannot find application settings: $configPath" }

$settings = @{}
Get-Content $configPath | ForEach-Object {
    $line = $_.Trim()
    if ($line -and -not $line.StartsWith(';') -and -not $line.StartsWith('#')) {
        $parts = $line -split '=', 2
        if ($parts.Count -eq 2) { $settings[$parts[0].Trim()] = $parts[1].Trim() }
    }
}

$required = @('Driver', 'Server', 'Port', 'Database', 'User', 'Password')
foreach ($key in $required) {
    if (-not $settings.ContainsKey($key)) { throw "Missing '$key' in $configPath" }
}

Add-Type -AssemblyName System.Data
$driver = $settings['Driver']
$connectionString = "Driver={$driver};Server=$($settings['Server']);Port=$($settings['Port']);Database=$($settings['Database']);Uid=$($settings['User']);Pwd=$($settings['Password']);OPTION=3;"
$connection = New-Object System.Data.Odbc.OdbcConnection($connectionString)
try {
    $connection.Open()
    $command = $connection.CreateCommand()
    $command.CommandText = 'SELECT VERSION(), DATABASE(), CURRENT_USER()'
    $reader = $command.ExecuteReader()
    if (-not $reader.Read()) { throw 'The connection succeeded but the server identity query returned no row.' }
    $version = [string]$reader.GetValue(0)
    $database = [string]$reader.GetValue(1)
    $account = [string]$reader.GetValue(2)
    $reader.Close()

    $tableCommand = $connection.CreateCommand()
    $tableCommand.CommandText = "SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() AND table_type='BASE TABLE'"
    $tableCount = [int]$tableCommand.ExecuteScalar()

    $usersCommand = $connection.CreateCommand()
    $usersCommand.CommandText = "SELECT COUNT(*) FROM users WHERE is_active=1 AND username IN ('admin','faculty','student')"
    $demoUsers = [int]$usersCommand.ExecuteScalar()

    if ($database -ne 'uarms') { throw "Connected to '$database', not the required 'uarms' database." }
    if ($tableCount -lt 15) { throw "Expected at least 15 UARMS tables, but found $tableCount." }
    if ($demoUsers -lt 3) { throw "Expected the three seeded demo accounts, but found $demoUsers active account(s)." }

    Write-Host 'ODBC DATABASE PREFLIGHT PASSED' -ForegroundColor Green
    Write-Host ("Server version : {0}" -f $version)
    Write-Host ("Database       : {0}" -f $database)
    Write-Host ("Authenticated  : {0}" -f $account)
    Write-Host ("Tables         : {0}" -f $tableCount)
    Write-Host ("Demo accounts  : {0}/3" -f $demoUsers)
}
catch {
    Write-Host 'ODBC DATABASE PREFLIGHT FAILED' -ForegroundColor Red
    Write-Host $_.Exception.Message
    throw $_.Exception.Message
}
finally {
    if ($connection.State -ne [System.Data.ConnectionState]::Closed) { $connection.Close() }
    $connection.Dispose()
}
