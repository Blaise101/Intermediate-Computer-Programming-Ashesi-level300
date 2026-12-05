# Implementation stages

## Stage 1 - Requirements analysis

Reviewed the 3-page CS313 assignment PDF and created a traceability checklist for stakeholders, Person inheritance, UML, MySQL CRUD, transcripts, graduation reporting, scalability, grade security and data integrity.

## Stage 2 - System design

Created the Use Case, Class and Database diagrams. Documented role workflows, relationships, data ownership and assumptions for admission/staff form fields not included in the brief.

## Stage 3 - Project setup

Created a Visual Studio 2022 x64 C++/CLI solution targeting .NET Framework 4.8, a MariaDB ODBC configuration INI and XAMPP-compatible database scripts.

## Stage 4 - Core implementation

Added the Person/Student/Faculty/AdminStaff classes, database helper, password hashing, authentication, role-scoped academic services, Admin CRUD metadata, course registration, grade entry, transcript and graduation queries.

## Stage 5 - User interface

Added sign-in, Admin management/report tabs, Faculty section/roster/grade controls, Student registration/transcript/fees tabs, and shared Logout/account switching.

## Stage 6 - Testing and correction

The student confirmed ODBC connectivity to MariaDB 10.11.16, a successful Visual Studio Debug | x64 build, all three demo logins and logout/account switching on 25 November 2026. The project records the actual build/setup errors and their corrections. Remaining CRUD, registration, grade and report acceptance tests are documented separately.

## Stage 7 - Final integration and delivery

The final archive contains the Visual Studio solution/source, XAMPP SQL scripts, UML PDFs and editable sources, report, user guide, optional presentation dataset, PowerShell preflight/build scripts, error history and acceptance procedure. A Person-deactivation transaction was refined for this final package after the earlier student-confirmed build; rebuild this final source once on Windows before presentation/submission.
