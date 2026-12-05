# Development Error History and Prevention Notes

This records the actual setup/build issues encountered while preparing UARMS and the corrections confirmed by the student.

## 1. phpMyAdmin import landed in the wrong selected database

**Symptom:** Tables first appeared under `test`, while `uarms` looked empty.  
**Correction:** Select `uarms` in the phpMyAdmin navigation tree, confirm the header says `Database: uarms`, then import the XAMPP setup file. The student confirmed all 15 tables then appeared under `uarms`.  
**Prevention:** Always check the database name in phpMyAdmin's header before importing SQL. Do not delete `test` to solve this issue.

## 2. MariaDB ODBC driver missing

**Symptom:** The 64-bit ODBC Drivers tab contained Microsoft Access/Excel/SQL Server drivers but no MariaDB driver.  
**Correction:** Install MariaDB Connector/ODBC 3.2, Windows 64-bit MSI.  
**Prevention:** This application uses `System::Data::Odbc`; it requires the ODBC driver. MariaDB Connector/C++ is a different API and is not a drop-in replacement for this source code.

## 3. Windows Application Control blocked `maodbc.dll`

**Symptom:** ODBC test returned IM003. Code Integrity events 3077 and 3033 said `maodbc.dll` did not meet Enterprise signing level. The DLL returned `NotSigned` from `Get-AuthenticodeSignature`. Smart App Control was On.  
**Correction recorded in the student's environment:** Smart App Control was switched Off, after which the ODBC test succeeded against MariaDB 10.11.16.  
**Prevention and safety:** Do not patch Code Integrity policy, download a replacement DLL from an untrusted website, or treat an unsigned driver as trusted. This archive does not contain the ODBC DLL. Reassess Windows Security after the demonstration. If re-enabling Smart App Control blocks the driver again, do not bypass policy by modifying registry or policy internals; use a Windows-trusted driver or an approved alternate connection architecture.

## 4. .NET Framework 4.8 targeting pack missing

**Symptom:** Visual Studio reported reference assemblies for `.NETFramework,Version=v4.8` were not found.  
**Correction:** Install the .NET Framework 4.8 Developer Pack / Targeting Pack, then restart Visual Studio.  
**Prevention:** Keep the target at .NET Framework 4.8 unless the project is intentionally migrated and fully retested.

## 5. C++/CLI security helper name collided with `System::Security`

**Symptom:** `Security` was ambiguous and password methods were reported missing.  
**Correction:** The helper class was renamed to `PasswordSecurity` and source references updated.  
**Prevention:** Use a specific project namespace/class name rather than a broad framework namespace name.

## 6. Windows Forms enum qualification errors

**Symptom:** `FixedDialog`, `DialogResult::Cancel`, `OK` and `Yes` were unresolved or ambiguous; several constructor expressions were misinterpreted.  
**Correction:** Qualify Windows Forms types explicitly, such as `System::Windows::Forms::FormBorderStyle::FixedDialog` and `System::Windows::Forms::DialogResult::OK`. Use explicit `System::Windows::Forms::Padding` where names collide.  
**Prevention:** Retain these explicit qualifications in `Forms.cpp`; do not simplify them during last-minute edits.

## 7. Windows GUI linker requested `WinMain`

**Symptom:** `unresolved external symbol WinMain` during linking.  
**Cause:** The project uses the Windows subsystem but had an entry-point mismatch.  
**Correction:** `Source/main.cpp` defines `wWinMain(...)`, compatible with the Unicode Windows GUI subsystem. The student confirmed Debug | x64 compiled successfully after this correction.  
**Prevention:** Do not replace `wWinMain` with `main`, and do not randomly change the Linker SubSystem setting.

## 8. Logout disposal method did not compile

**Symptom:** `'Dispose' is not a member of 'UARMS::DashboardForm'`.  
**Correction:** The login flow uses C++/CLI deterministic destruction (`delete dashboard`) after `ShowDialog` returns. The student confirmed logout/account switching works after this correction.  
**Prevention:** Preserve this lifecycle pattern when changing the login/dashboard flow.

## 9. PowerShell script path was resolved relative to the wrong folder

**Symptom:** The script file was reported missing when PowerShell's current directory was `VisualStudioProject`.  
**Correction:** Run the script from the project root, or invoke it using the full path. The scripts use `$PSScriptRoot` internally to locate project files.  
**Prevention:** Open PowerShell in the extracted project root before running `Scripts/test_odbc_connection.ps1`.

## 10. Confirmed local milestones

The student reported these results on 25 November 2026:

- ODBC connection succeeded: MariaDB `10.11.16`, database `uarms`, account `uarms_app@localhost`.
- Visual Studio Debug | x64 build: `1 succeeded, 0 failed`.
- Admin, Faculty and Student demo logins all succeeded.
- Logout and account switching worked.

The remaining CRUD, registration, grade-entry and report acceptance tests must still be performed in the final Windows build. This document does not claim those tests have passed.
