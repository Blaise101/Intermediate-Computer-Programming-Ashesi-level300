$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

$required = @(
  'README.md','HOW_TO_RUN.md','START_HERE.txt','VisualStudioProject/UARMS.sln',
  'VisualStudioProject/UARMS/UARMS.vcxproj',
  'VisualStudioProject/UARMS/Source/main.cpp',
  'VisualStudioProject/UARMS/Source/Database.cpp',
  'VisualStudioProject/UARMS/Source/Security.cpp',
  'VisualStudioProject/UARMS/Source/Services.cpp',
  'VisualStudioProject/UARMS/Source/Forms.cpp',
  'VisualStudioProject/UARMS/Include/UARMS/Models.h',
  'VisualStudioProject/UARMS/Include/UARMS/Forms.h',
  'VisualStudioProject/UARMS/config/appsettings.ini',
  'Database/00_xampp_setup.sql','Database/04_presentation_demo_data.sql','Database/05_verify_database.sql',
  'UML_Diagrams/use_case.pdf','UML_Diagrams/class_diagram.pdf','UML_Diagrams/database_erd.pdf',
  'Reports/Project_Report.pdf','Documentation/FINAL_READINESS_CHECKLIST.md',
  'Documentation/PRESENTATION_GUIDE.md','Documentation/ERROR_HISTORY_AND_PREVENTION.md',
  'Documentation/ACCEPTANCE_TEST_PROCEDURE.md','Documentation/SCREEN_BY_SCREEN_ACTION_MAP.md','Documentation/ADMIN_SIDEBAR_NAVIGATION.md','Documentation/BUILD_ERROR_FIXES.md',
  'Documentation/architecture.md','Documentation/data_dictionary.md','Documentation/requirements_checklist.md','Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md',
  'Documentation/testing_plan.md','Documentation/SHA256SUMS.txt',
  'Reports/Project_Report.md','Reports/implementation_stages.md'
)
$missing = @()
foreach ($relative in $required) {
  if (-not (Test-Path (Join-Path $root $relative))) { $missing += $relative }
}
if ($missing.Count -gt 0) {
  Write-Host 'Missing required files:' -ForegroundColor Red
  $missing | ForEach-Object { Write-Host " - $_" }
  exit 1
}

[xml]$project = Get-Content (Join-Path $root 'VisualStudioProject/UARMS/UARMS.vcxproj')
$projectDir = Join-Path $root 'VisualStudioProject/UARMS'
$ns = New-Object System.Xml.XmlNamespaceManager($project.NameTable)
$ns.AddNamespace('m','http://schemas.microsoft.com/developer/msbuild/2003')
$referenced = @($project.SelectNodes('//m:ClCompile | //m:ClInclude | //m:None', $ns))
foreach ($node in $referenced) {
  $include = $node.GetAttribute('Include')
  if ($include) {
    $path = Join-Path $projectDir ($include -replace '\\','/')
    if (-not (Test-Path $path)) { throw "Project references a missing file: $include" }
  }
}

$main = Get-Content (Join-Path $projectDir 'Source/main.cpp') -Raw
if ($main -notmatch 'wWinMain') { throw 'Expected the tested Windows GUI entry point wWinMain was not found.' }
$forms = Get-Content (Join-Path $projectDir 'Source/Forms.cpp') -Raw
$services = Get-Content (Join-Path $projectDir 'Source/Services.cpp') -Raw
$database = Get-Content (Join-Path $projectDir 'Source/Database.cpp') -Raw
$requiredActions = @('AdminAdd','AdminEdit','AdminDeactivate','AdminCreateLogin','RunReport','SaveFacultyGrade','EnrollStudent','Logout','InitializeAdminSidebar','InitializeAdminOverview','AdminNavigationClicked')
foreach ($action in $requiredActions) {
  if ($forms -notmatch [regex]::Escape($action)) { throw "Required application action not found: $action" }
}
if ($services -notmatch 'UPDATE users SET is_active=0 WHERE person_id=\?') { throw 'Safe Person deactivation must disable the linked login.' }
if ($services -notmatch 'UPDATE students SET status=\x27Inactive\x27 WHERE person_id=\?') { throw 'Safe Person deactivation must deactivate Student role records.' }
if ($database -notmatch 'MariaDB ODBC 3\.2 Driver') { throw 'MariaDB ODBC 3.2 must be the default configured driver.' }
if ($forms -match 'dashboard->Dispose\(') { throw 'Do not call DashboardForm::Dispose directly; retain C++/CLI delete dashboard lifecycle.' }
if ($forms -match 'ItemSize\s*=\s*Drawing::Size\(1,\s*1\)') { throw 'A hidden 1x1 clickable tab strip is not allowed; use visible page tabs.' }
$requiredLayoutFeatures = @('TableLayoutPanel\^ shell','AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi','Register for selected course','Refresh transcript','Refresh fees','FlowLayoutPanel\^ toolbar','TableLayoutPanel\^ managementLayout','TableLayoutPanel\^ reportsLayout','TableLayoutPanel\^ gradePanel','TableLayoutPanel\^ sidebarLayout','TableLayoutPanel\^ registrationLayout','TableLayoutPanel\^ transcriptLayout','TableLayoutPanel\^ feesLayout','ClientSize = Drawing::Size\(520, 380\)')
foreach ($feature in $requiredLayoutFeatures) { if ($forms -notmatch $feature) { throw "Responsive UI feature missing: $feature" } }
$forbiddenDockMixes = @('management->Controls->Add\(_adminGrid\)','reports->Controls->Add\(_reportGrid\)','registration->Controls->Add\(_availableGrid\)','transcript->Controls->Add\(_transcriptGrid\)','fees->Controls->Add\(_feesGrid\)')
foreach ($pattern in $forbiddenDockMixes) { if ($forms -match $pattern) { throw "A grid must use its dedicated table-layout row, not a competing direct Dock arrangement: $pattern" } }
$requiredSidebarTargets = @('entity:Persons','entity:Students','entity:Faculty','entity:Admin Staff','entity:Users','entity:Departments','entity:Programmes','entity:Courses','entity:Course Sections','entity:Semesters','entity:Enrollments','entity:Grades','entity:Fees','entity:Graduation Classes','report:Graduating students','report:Student transcript')
foreach ($target in $requiredSidebarTargets) { if ($forms -notmatch [regex]::Escape($target)) { throw "Required Admin sidebar destination missing: $target" } }
$sql = Get-Content (Join-Path $root 'Database/00_xampp_setup.sql') -Raw
$expectedTables = @('departments','programmes','persons','students','faculty','admin_staff','users','semesters','courses','course_sections','enrollments','grades','fees','graduation_classifications','audit_logs')
foreach ($table in $expectedTables) {
  if ($sql -notmatch ("CREATE TABLE IF NOT EXISTS\s+" + [regex]::Escape($table) + '\b')) {
    throw "Expected database table definition missing: $table"
  }
}

Write-Host 'PROJECT STRUCTURE CHECK PASSED' -ForegroundColor Green
Write-Host ("Project references checked : {0}" -f $referenced.Count)
Write-Host ("Required database tables   : {0}" -f $expectedTables.Count)
Write-Host 'Role actions, Admin sidebar destinations, safe Person deactivation, MariaDB ODBC, wWinMain, reserved toolbar/grid rows and responsive layout checks found.'
Write-Host 'This is a static check; it does not replace the Windows build or live click-through tests.' -ForegroundColor Yellow
