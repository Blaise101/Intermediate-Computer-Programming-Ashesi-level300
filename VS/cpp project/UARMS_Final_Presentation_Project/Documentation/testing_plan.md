# Testing plan and verification record

## Confirmed in the student's Windows environment (25 November 2026)

| Test ID | Test | Student-reported result |
|---|---|---|
| W-01 | Visual Studio 2022 Debug | x64 build | Passed: 1 succeeded, 0 failed (before final packaging-only documentation and Person-deactivation refinement) |
| W-02 | ODBC connection | Passed: MariaDB 10.11.16, database `uarms`, account `uarms_app@localhost` |
| W-03 | Admin sign-in | Passed |
| W-04 | Faculty sign-in | Passed |
| W-05 | Student sign-in | Passed |
| W-06 | Logout/account switching | Passed for all three roles |
| W-07 | XAMPP/phpMyAdmin schema | Passed: 15 tables visible under `uarms` |

The confirmations above were provided by the student during setup. They were not independently executed in this Linux packaging environment.

## Included static/package checks

- Solution and project files exist.
- Visual Studio project XML can be parsed.
- Every source/header/config file referenced by the project is included.
- SQL setup defines the expected 15 tables.
- UI source contains the Admin, Faculty, Student and Logout action handlers.
- The Windows GUI entry point is `wWinMain`.
- UML and report PDFs are included.
- ZIP structure and file checksums are verified during packaging.

## Remaining Windows acceptance tests

| Test ID | Test | Expected result | Status |
|---|---|---|---|
| A-01 | Admin create a Person | Row persists; generated person ID visible | Pending |
| A-02 | Admin edit a record | Updated field persists after refresh | Pending |
| A-03 | Admin create role record and login | New role-linked account can sign in | Pending |
| A-04 | Admin Person deactivation | Linked role records and login disabled in one transaction; Person/history retained | Pending; rebuild final source first |
| A-05 | Student registration | Valid current-semester section is registered | Pending |
| A-06 | Duplicate registration | Duplicate is not offered/rejected | Pending |
| A-07 | Full/inactive section | Registration is rejected | Pending |
| A-08 | Faculty grade entry | Grade is saved for an enrollment in that faculty member's section | Pending |
| A-09 | Unauthorized Faculty grade attempt | Grade write is rejected | Pending |
| A-10 | Student transcript and fees | Only the signed-in student's own rows are displayed | Pending |
| A-11 | Admin transcript report | Student-number lookup returns course-level grade rows | Pending |
| A-12 | Graduation report | Only students meeting configured credit and CGPA rules appear | Pending |
| A-13 | Optional demo graduate | `DEMO-GRAD-001` appears after optional seed import | Pending |
| A-14 | Release | Release | x64 build succeeds | Pending |
| A-15 | Performance | 10,000+ student benchmark meets agreed response times | Not performed |

## Important interpretation

The current archive includes an updated Person-deactivation implementation added after the student confirmed the earlier Debug build. The updated source has not been compiled in this environment. Rebuild Debug | x64 on the student's Windows computer after extracting this final archive, then complete the pending tests above. Do not treat static checks as proof of a live database action.
