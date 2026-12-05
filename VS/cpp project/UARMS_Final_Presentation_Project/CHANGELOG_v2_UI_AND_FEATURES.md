# UARMS v2 - what changed

**Build status: NOT yet compiled.** These changes were written and statically checked on a Linux machine without Visual Studio or MariaDB.
Rebuild on Windows (Debug | x64) and walk through the checklist at the bottom before presenting.

## Database (no schema change - existing scripts still import unchanged)
- The 15-table `uarms` schema from `00_xampp_setup.sql` is used as-is. `audit_logs` is now actually written to.
- Server-side admin search (LIKE across every column, max 1,000 rows shown with a total count) so 10,000+ students stay responsive.
- New queries: student/faculty KPI summaries, current registrations, drop course, outstanding fees, section enrolment summary, audit log.
- Re-registering for a section after dropping it is allowed (withdrawn row is reactivated).

## Application
- Modern theme (slate/indigo), split login screen that collapses on narrow windows, fade-in, show-password, quick demo sign-in buttons, 5-attempt/30-second throttle.
- Admin: Overview with six KPI cards, search box, Export CSV, double-click to edit, headings per entity.
- Record editor now uses dropdowns for related records (department, programme, semester, course, student, faculty, ...), choices (status, role, gender, grade), date pickers, Yes/No flags and validated numbers instead of typing IDs.
- Create login picks from people who already have a role record and no login.
- Reports: Graduating students (name, GPA, class), Student transcript (shows CGPA), Outstanding fees, Section enrolment summary, Audit log - all exportable to CSV.
- Faculty: KPI strip, grade letter dropdown, roster export. Student: KPI strip (CGPA, credits, courses, fee balance), register AND drop, transcript export.
- Friendlier messages for duplicate, foreign-key and CHECK-constraint errors (data-integrity requirement).
- Audit trail: login, failed login, logout, create/update/deactivate, grade saved, enrol, drop.

## Files changed
`Include/UARMS/Forms.h`, `Include/UARMS/Services.h`, `Source/Forms.cpp`, `Source/Services.cpp`. Project file, SQL scripts and connection settings are unchanged.

## Test checklist (tick after running)
1. Rebuild Solution, Debug | x64: 0 errors.
2. Login screen: resize window narrow/wide; Test database; demo buttons for all 3 roles.
3. Admin: every sidebar item loads; search "demo"; Add a Person, then a Student using the dropdowns; Edit via double-click; Create login; Export CSV opens in Excel.
4. Admin reports: all five run; transcript for DEMO-CS-001 shows CGPA in the status bar.
5. Faculty: pick section, student, save grade; KPI "grades pending" drops.
6. Student: register for a section, drop it, check transcript, fees and KPI strip.
7. Audit log report shows the actions above.
