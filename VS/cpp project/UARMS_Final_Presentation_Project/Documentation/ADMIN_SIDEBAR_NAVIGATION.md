# UARMS Admin Sidebar Navigation

The Admin workspace has a dark navy vertical sidebar below the top banner. The top banner continues to show `UARMS`, the signed-in user's name and role, and the Logout button. The bottom status bar remains visible. The three main content pages (`Overview`, `Record management`, and `Academic reports`) also have full-size visible tabs; there is no hidden 1-pixel tab strip.

## Initial screen

After Admin login, the application opens to the **Persons** record grid, preserving the original landing view and nine-column Persons layout. The Overview page is available from the first sidebar item and the visible `Overview` page tab.

## Sidebar groups and destinations

| Group | Sidebar item | Destination |
|---|---|---|
| Workspace | Overview | Summary cards and quick actions |
| People & Access | Persons | Persons data grid and CRUD actions |
| People & Access | Students | Student records and CRUD actions |
| People & Access | Faculty | Faculty records and CRUD actions |
| People & Access | Admin staff | Admin staff records and CRUD actions |
| People & Access | User accounts | User accounts and active status; use Create login for secure account creation |
| Academic Setup | Departments | Department records |
| Academic Setup | Programmes | Programme records |
| Academic Setup | Courses | Course catalogue |
| Academic Setup | Course sections | Course/semester/faculty sections |
| Academic Setup | Semesters | Academic semesters |
| Records & Finance | Enrollments | Student course enrolments |
| Records & Finance | Grades | Grade records |
| Records & Finance | Fees | Fee records |
| Records & Finance | Graduation classes | Configurable classification bands |
| Reports | Graduation list | Graduation eligibility report |
| Reports | Student transcript | Transcript lookup by student number |

## Overview cards

The Overview page displays four database counts from MariaDB: active students, active faculty, active courses and fee records with Pending or Partially Paid status. If the database is temporarily unavailable when the dashboard is created, the cards display an em dash rather than preventing the form from opening.

Quick actions on Overview reuse the same navigation handler as the sidebar. They open Students, Courses or the Graduation list.

## Verification

1. Sign in as `admin`.
2. Confirm the Persons grid is visible and the sidebar is present.
3. Confirm the Overview, Record management, and Academic reports page tabs are visibly full-size. Click each sidebar item and confirm the expected grid/report opens.
4. Click Overview and test all three quick actions.
5. Confirm the top banner Logout returns to the login screen.

This is a navigation and interface guide. It does not certify that every CRUD or report action has passed live database testing; record those outcomes in `ACCEPTANCE_TEST_PROCEDURE.md`.
