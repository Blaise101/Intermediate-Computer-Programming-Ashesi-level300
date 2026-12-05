# University Academic Record Management System (UARMS)

CS313 Intermediate Computer Programming semester project. UARMS is a Visual C++/CLI Windows Forms desktop application with a MariaDB backend, modelled using UML Use Case, Class and Database/ER diagrams.

## What is included

- Visual Studio 2022 solution and complete C++/CLI source/header files.
- Role-based Admin, Faculty and Student workspaces.
- Admin workspace with a persistent left sidebar, Overview KPI cards, grouped People & Access, Academic Setup, Records & Finance, and Reports navigation. The Persons grid remains the initial Admin landing view.
- Admin actions: Add, Edit, Deactivate / delete, Refresh, Create login and academic reports, accessible through the sidebar.
- Faculty actions: assigned sections, student roster and grade entry.
- Student actions: course registration, transcript and fee views.
- Logout/account switching for all roles.
- MariaDB/XAMPP schema, seed data, database-user setup and optional presentation records.
- UML PDFs plus editable DOT/SVG sources.
- Project report, run guide, architecture notes, data dictionary, known-error history, screen/action map, presentation guide and acceptance checklist.
- PowerShell scripts for project preflight, ODBC/database verification and Debug/Release builds.

## Current verified status

The student reported these milestones on 25 November 2026:

- XAMPP/phpMyAdmin running and `uarms` database with 15 tables present.
- MariaDB ODBC 3.2 64-bit driver installed.
- ODBC connection succeeded to MariaDB 10.11.16 as `uarms_app@localhost`.
- Visual Studio 2022 Debug | x64 build succeeded: 1 succeeded, 0 failed.
- Admin, Faculty and Student demo logins succeeded.
- Logout/account switching works.

These are student-reported results from the actual Windows machine. After that successful build, the final archive received a transactional Person-deactivation improvement and this Admin sidebar/Overview interface update. Rebuild this sidebar revision in Debug | x64 before presenting; the previous successful build does not certify the newly changed interface source. The final CRUD, registration, grade-entry, transcript, graduation-report and Release-build acceptance tests are listed separately and should be marked only after they are performed.

## Quick start

1. Start XAMPP Apache and MySQL/MariaDB.
2. Open `http://localhost/phpmyadmin` and confirm the `uarms` database is present.
3. Open PowerShell in this folder and run `Scripts/test_odbc_connection.ps1`.
4. Open `VisualStudioProject/UARMS.sln` in Visual Studio 2022.
5. Select Debug | x64, rebuild and press Ctrl+F5.
6. See `START_HERE.txt` for the shortest start path and `HOW_TO_RUN.md` for full setup, credentials, optional demo data and troubleshooting.

## Demo accounts

| Role | Username | Password |
|---|---|---|
| Admin | `admin` | `Admin@12345` |
| Faculty | `faculty` | `Faculty@12345` |
| Student | `student` | `Student@12345` |

All records and credentials are fictional demonstration data. Do not use these passwords with real student records.

## Before submission

- Complete `Documentation/FINAL_READINESS_CHECKLIST.md` and `Documentation/ACCEPTANCE_TEST_PROCEDURE.md`.
- Confirm official Student Admission and Academic Staff form fields if the forms become available.
- Confirm official graduation credit and classification rules.
- Rename the top-level project folder using your real university index number.
- Submit one ZIP containing the entire folder.


## Responsive layout revision

The current UI revision reserves separate layout regions for the dashboard header, content and status bar; exposes full-size page tabs instead of hidden one-pixel tabs; uses wrapping action toolbars in separate reserved layout rows; and gives Student transcript/fees visible refresh actions. Student grids and their toolbars now occupy different table-layout rows so they cannot overlap by Dock order. Review `Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md` and complete the visual checks on the target Windows computer after rebuilding.
