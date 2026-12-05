# UARMS - Complete Setup and Run Guide

> **v2 update:** UI redesign, typed record editor, search, CSV export, extra reports, audit log and course drop. See `CHANGELOG_v2_UI_AND_FEATURES.md`. These changes have not been compiled yet - rebuild and run the checklist in that file first. Database scripts and connection settings are unchanged.

**Target environment:** Windows 11, Visual Studio 2022, XAMPP MariaDB, MariaDB Connector/ODBC 3.2 (64-bit).  
**Project type:** C++/CLI Windows Forms, .NET Framework 4.8, x64.

This guide reflects the setup that the student reported working on 25 November 2026: XAMPP/phpMyAdmin, the `uarms` database, MariaDB ODBC 3.2, ODBC authentication, Visual Studio Debug | x64 build, all three demo logins and logout/account switching.

## 1. Start XAMPP

1. Open XAMPP Control Panel (commonly `C:\xampp\xampp-control.exe`).
2. Start **Apache** and the **MySQL**-labelled service. XAMPP bundles MariaDB, even though the control panel calls the service MySQL.
3. Confirm both modules are green.
4. Open `http://localhost/phpmyadmin`.
5. In phpMyAdmin's left navigation, click **uarms** and confirm the page header says `Database: uarms` before importing or running SQL.

## 2. Database installation choices

### If `uarms` is already installed

Do not re-import the main setup file. The student has already created the database and all 15 tables. Proceed to the ODBC test in section 4.

To add the optional presentation scenario:

1. In phpMyAdmin, click **uarms** in the left sidebar.
2. Confirm the main panel header says `Database: uarms`.
3. Click **Import**.
4. Choose `Database/04_presentation_demo_data.sql`.
5. Keep the format as SQL and click **Import / Go**.
6. Wait for the success message. This script adds fictional presentation rows only. It does not change the standard `BSC-CS` programme's 120-credit requirement.

To inspect database counts, select **uarms** and open its **SQL** tab, then run the contents of `Database/05_verify_database.sql`.

### If setting up on a new computer

Use only `Database/00_xampp_setup.sql` as the initial one-file setup:

1. Start XAMPP Apache and MySQL/MariaDB.
2. Open `http://localhost/phpmyadmin`.
3. Click **Import** at the server level (no database needs to be selected yet).
4. Choose `Database/00_xampp_setup.sql` and click **Import / Go**.
5. After import, click `uarms` in the left sidebar and confirm its 15 tables.

The one-file setup creates the schema, fictional demo records, three login accounts and the `uarms_app` database user. Do not import it together with the separate `01_schema.sql`, `02_seed_demo_data.sql` and `03_create_application_user.sql` route. Those files are an alternative installation path.

**Important phpMyAdmin lesson:** Always check the selected database at the top of the page. During the original setup the script was first run while `test` was selected. The correct import was then repeated with `uarms` explicitly selected. Keep `test` untouched; it is not used by UARMS.

## 3. Install and check the ODBC driver

The application code uses `System::Data::Odbc`, so it requires the **MariaDB Connector/ODBC** driver. MariaDB Connector/C++ is a different API and is not a drop-in replacement for the current source code.

1. Install MariaDB Connector/ODBC **3.2 Windows 64-bit MSI** from the official MariaDB connector page: https://mariadb.com/downloads/connectors/odbc-connector/.
2. Open **ODBC Data Sources (64-bit)** from the Windows Start menu.
3. On the **Drivers** tab, confirm `MariaDB ODBC 3.2 Driver` appears.
4. This project uses a DSN-less connection string. Do not create a DSN.

## 4. Check database credentials and connection

Open `VisualStudioProject/UARMS/config/appsettings.ini`. It should contain:

```ini
Driver=MariaDB ODBC 3.2 Driver
Server=127.0.0.1
Port=3306
Database=uarms
User=uarms_app
Password=ChangeThisPassword!2026
```

The `Driver=` value must exactly match the name shown in the 64-bit ODBC Drivers tab. The XAMPP database service must be running on the configured port.

Open PowerShell in the **UARMS_Final_Presentation_Project** root folder and run:

```powershell
.\Scripts\test_odbc_connection.ps1
```

Expected output begins with `ODBC DATABASE PREFLIGHT PASSED` and shows MariaDB version, database `uarms`, authenticated account, at least 15 tables and 3 demo accounts. This is the quickest way to separate driver/database issues from Visual Studio build issues.

### Windows Application Control note

On the student's computer, Windows Code Integrity logged events 3077 and 3033 for `maodbc.dll`; the DLL was reported as unsigned and Smart App Control was On. The ODBC test succeeded after the student switched Smart App Control Off. This archive does not include the ODBC DLL. Do not download a replacement DLL from an untrusted site, alter Code Integrity policies, or change the registry to bypass Windows security. Reassess Windows Security after the course demo. If the driver is blocked again, use a driver approved and trusted by Windows or adopt an alternate approved connection architecture.

## 5. Visual Studio prerequisites

In Visual Studio Installer > Modify for Visual Studio 2022, confirm these are installed:

- Desktop development with C++ workload.
- C++/CLI support for v143 build tools.
- MSVC v143 x64/x86 build tools.
- Windows 10 or Windows 11 SDK.
- .NET Framework 4.8 Developer Pack / Targeting Pack.

The .NET 4.8 Developer Pack is required because Visual Studio reported that the reference assemblies for `.NETFramework,Version=v4.8` were missing. Install the Developer Pack (not just the Runtime), then restart Visual Studio.

## 6. Open and build the solution

1. Open `VisualStudioProject/UARMS.sln`.
2. Select **Debug** and **x64** in the Visual Studio toolbar.
3. Choose **Build > Rebuild Solution**.
4. The student confirmed that the prior final package built successfully: `1 succeeded, 0 failed`. This sidebar revision adds new Admin navigation and Overview UI source after that confirmation, so rebuild this exact revision before presenting.
5. Press **Ctrl+F5** to launch UARMS.

The project uses the Windows GUI subsystem and the tested `wWinMain(...)` entry point in `Source/main.cpp`. Do not replace it with `main(...)` or change the linker subsystem. The project uses the .NET Framework 4.8 target and `CLRSupport=true`; retain the C++/CLI project settings.

For a repeatable rebuild of both configurations, open PowerShell in the project root and run:

```powershell
.\Scripts\build_solution.ps1
```

That script rebuilds Debug | x64 and Release | x64 using the installed Visual Studio MSBuild. It is an additional build check; the student-reported confirmed build was Debug | x64.

The executable is generated at:

```text
VisualStudioProject\bin\x64\Debug\UARMS.exe
```

The `config` folder containing `appsettings.ini` is copied beside the executable. Keep it with the EXE.

## 7. Demo accounts and actual application actions

| Role | Username | Password | Workspace actions |
|---|---|---|---|
| Admin | `admin` | `Admin@12345` | Left sidebar navigation, Overview cards, Add, Edit, Deactivate / delete, Refresh, Create login, Run report |
| Faculty | `faculty` | `Faculty@12345` | Refresh sections, select roster, Save grade |
| Student | `student` | `Student@12345` | Register, Refresh, view transcript, view fees |

### Admin sidebar navigation

The Admin workspace opens on the **Persons** grid, with a persistent navy sidebar on the left. The **Overview** item opens summary cards for active students, active faculty, active courses and open fee records. Sidebar destinations are grouped as follows:

- **People & Access:** Persons, Students, Faculty, Admin staff, User accounts.
- **Academic Setup:** Departments, Programmes, Courses, Course sections, Semesters.
- **Records & Finance:** Enrollments, Grades, Fees, Graduation classes.
- **Reports:** Graduation list and Student transcript.

Selecting a sidebar item opens the existing record-management or report screen and selects the matching entity/report. The top banner retains Logout. The three quick actions on Overview use the same navigation handlers as the sidebar.

All dashboards also have a **Logout** button. Confirm sign-out to return to the login screen and switch to another account without closing UARMS.

### Responsive UI and visible controls

This revision uses dedicated table-layout rows/columns for the dashboard shell, Admin sidebar, Admin record and report toolbars, Faculty grade editor, Student toolbars and grids, and Record Editor. Toolbars and grids are placed in separate table-layout rows so one cannot cover the other. Admin has full-size visible tabs (`Overview`, `Record management`, `Academic reports`) as well as its sidebar; no 1-pixel hidden tabs remain. Faculty and Student tab headers are full-size. Student registration, transcript and fees each have a visible toolbar, including refresh actions. Toolbars wrap on narrower desktop widths, the Admin sidebar scrolls independently, the Overview scrolls vertically, and grids expose horizontal scrollbars for wide records.

After the first rebuild, complete `Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md`. Check maximized and restored window sizes and, where available, Windows display scaling at 100%, 125% and 150%. The interface is designed for desktop sizes no smaller than 920 x 640; it is not a mobile layout. Static source checks cannot prove that the controls are visually clear on every Windows display, so mark the visual checklist only after checking the running app.

### Admin workflow for creating a Student or Faculty account

The database separates common person information from role-specific information:

1. In the Admin sidebar, click **Persons**, then click **Add** in the record toolbar.
2. Save the new person and note the generated `person_id`.
3. In the sidebar, click **Students**, **Faculty** or **Admin staff**, then click **Add**.
4. Enter the existing Person ID and the required role-specific values.
5. Click **Create login** and use the same Person ID, an unused username, the matching role and a password of at least 10 characters.

Do not try to add a password through the generic Users editor. The dedicated Create login action creates the salt and password hash.

## 8. Presentation-ready dataset

If you want all three roles to have useful records to demonstrate, import `Database/04_presentation_demo_data.sql` once after the main setup.

It adds:

- `DEMO-GRAD-001`, a fictional graduate in a separate demonstration programme that requires 3 credits, with a B+ grade and expected CGPA 3.30. The graduation report should show `Second Class Upper` according to the sample classification table.
- `DEMO-REG-A`, an assigned Faculty section containing the existing demo Student in its roster.
- `DEMO-REG-B`, an available course section for the Student Register action.

The default `BSC-CS` programme remains at 120 credits. The small demonstration programme is only to prove the graduation-list workflow; neither its threshold nor the grade-class names should be represented as official Ashesi policy.

## 9. Final acceptance checks

Run the following in order:

```powershell
.\Scripts\verify_project.ps1
.\Scripts\test_odbc_connection.ps1
```

Then use the real application to perform the steps in `Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md`, followed by `Documentation/ACCEPTANCE_TEST_PROCEDURE.md`. Use `Documentation/SCREEN_BY_SCREEN_ACTION_MAP.md` to identify each real application button and `Documentation/ACCEPTANCE_TEST_PROCEDURE.md` to exercise it. Use `Documentation/FINAL_READINESS_CHECKLIST.md` to record actual pass/fail results. Do not mark a function as tested just because its button is visible.

## 10. Troubleshooting based on the errors already encountered

| Error / symptom | Correct action |
|---|---|
| `-File .\Scripts\test_odbc_connection.ps1 does not exist` | Open PowerShell in the project root, then run the command. The script path is relative to the current directory. |
| phpMyAdmin tables appear under `test` | Click `uarms`, verify the header says `Database: uarms`, then import the intended file. |
| ODBC IM003, driver not loaded | Check the exact driver name in ODBC Data Sources (64-bit), XAMPP service/port, and Windows Code Integrity events. |
| `maodbc.dll` blocked by Application Control | Do not patch Windows security policy. Use a Windows-trusted driver or approved connection architecture. |
| `.NETFramework,Version=v4.8` reference assemblies missing | Install .NET Framework 4.8 Developer Pack / Targeting Pack; restart Visual Studio. |
| `'Security' is ambiguous` | Keep the project helper class named `PasswordSecurity`. |
| Windows Forms `FixedDialog` / `DialogResult` names ambiguous | Keep the explicit `System::Windows::Forms::...` qualifications in source. |
| `unresolved external symbol WinMain` | Keep `wWinMain(...)` in `Source/main.cpp` and the Windows linker subsystem. |
| `'Dispose' is not a member of DashboardForm` | Keep the working C++/CLI `delete dashboard;` lifecycle in `LoginClicked`; do not replace it with `dashboard->Dispose()`. |

## 11. Submission notes and limitations

- Rename the top-level folder to your actual university index number before submission.
- Keep the complete folder structure; compress the top-level index-number folder as one ZIP.
- The admission and Academic Staff application forms were not included in the uploaded assignment PDF. The model fields are documented assumptions until you obtain those forms.
- Graduation credits and grade classification thresholds are configurable demo assumptions, not verified Ashesi policy.
- The project is an academic prototype, not a production student-information system. Change the demo credentials before storing any real data.
