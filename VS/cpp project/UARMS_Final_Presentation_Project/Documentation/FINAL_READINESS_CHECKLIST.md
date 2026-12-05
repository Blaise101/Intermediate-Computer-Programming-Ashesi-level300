# UARMS - Final Readiness and Acceptance Checklist

**Environment:** Windows 11, Visual Studio 2022, XAMPP MariaDB 10.11.16, MariaDB ODBC 3.2 (64-bit).  
**Last student-reported verification:** 25 November 2026.

This checklist separates actions already confirmed by the student from acceptance tests that still need to be performed. Do not mark a test passed merely because its button exists.

## A. Environment and build - student-reported as passed

- [x] XAMPP Apache and MySQL-labelled (MariaDB) modules start successfully.
- [x] phpMyAdmin opens at `http://localhost/phpmyadmin`.
- [x] The `uarms` database contains the 15 project tables.
- [x] MariaDB ODBC 3.2 Driver is installed in the 64-bit ODBC driver list.
- [x] ODBC connection test succeeds against MariaDB 10.11.16.
- [x] ODBC connection authenticates as `uarms_app@localhost` and selects `uarms`.
- [x] Visual Studio 2022 Debug | x64 build succeeded with 1 project succeeded and 0 failed.
- [x] Admin, Faculty and Student demo accounts all log in successfully.
- [x] Logout returns to the login screen and allows switching accounts.

These are recorded from the student's console output and confirmation; they were not independently executed in this Linux packaging environment.

## B. Admin acceptance tests - run in the Windows application

- [ ] Open **Record management**; confirm the entity picker loads.
- [ ] Select **Persons**, click **Add**, create a clearly marked test person, then confirm it appears after refresh.
- [ ] Select that person and click **Edit**; change a harmless field and confirm the change persists.
- [ ] Create the matching Student/Faculty/Admin Staff role record using the person ID; confirm it appears in its list.
- [ ] Click **Create login**; create a test account with a password of at least 10 characters and the matching role. Confirm the new user appears under **Users**.
- [ ] Select a test record and click **Deactivate / delete**; confirm the confirmation prompt appears and the correct record is affected.
- [ ] Run the **Student transcript** report for `DEMO-CS-001`.
- [ ] Run the **Graduating students** report after importing `Database/04_presentation_demo_data.sql`; expect `DEMO-GRAD-001` to appear.

## C. Faculty acceptance tests

- [ ] Sign out and sign in as `faculty`.
- [ ] Open **My teaching**; confirm assigned course sections load.
- [ ] Select the `DEMO-REG-A` section and confirm the demo student appears in the roster after importing presentation data.
- [ ] Select the demo student; enter a valid grade letter and numeric score; click **Save grade**.
- [ ] Confirm the saved grade appears in the roster after refresh.
- [ ] Confirm the Faculty account cannot see or edit a section assigned to another faculty member (use a test section if one is available).

## D. Student acceptance tests

- [ ] Sign out and sign in as `student`.
- [ ] Open **Course registration**; confirm `DEMO-REG-B` is available after importing presentation data.
- [ ] Select it and click **Register**; confirm the registration-success message appears.
- [ ] Refresh and confirm the same section is no longer available, preventing duplicate registration.
- [ ] Open **My transcript**; confirm course history and any grade saved by Faculty appear.
- [ ] Open **My fees**; confirm the demonstration fee and outstanding balance appear.
- [ ] Confirm a Student account sees only the signed-in student's records.

## E. Database verification

- [ ] Run `Scripts/test_odbc_connection.ps1`; expect a successful connection, `uarms`, at least 15 tables and 3 seeded demo logins.
- [ ] Run `Database/05_verify_database.sql` in phpMyAdmin with `uarms` selected.
- [ ] Confirm `enrollments_without_student` and `grades_without_enrollment` are both zero.
- [ ] Confirm the presentation graduate query returns one row after importing the optional presentation data.

## F. Build and release checks

- [ ] Run `Scripts/verify_project.ps1` from the project root.
- [ ] Run `Scripts/build_solution.ps1` from the project root; it rebuilds Debug | x64 and Release | x64.
- [ ] Launch the Debug executable and complete the Admin -> Faculty -> Student -> Logout sequence.
- [ ] Confirm `config/appsettings.ini` exists beside the executable in the build output.

## G. UI visibility and responsiveness - must be tested on Windows after this revision

- [ ] Confirm the Admin page tabs `Overview`, `Record management` and `Academic reports` are full-size and visible; no 1-pixel clickable strip remains.
- [ ] Confirm the Admin sidebar menu scrolls independently between its logo and profile blocks.
- [ ] Confirm Admin record/report toolbars wrap without covering or hiding controls; their grids occupy separate reserved rows.
- [ ] Confirm Faculty section and roster grids have separate visible areas and the grade fields plus Save grade remain visible.
- [ ] Confirm Student page tabs are full-size; Register, Refresh courses, Refresh transcript and Refresh fees are visible.
- [ ] Confirm each page grid begins below its toolbar and does not cover it.
- [ ] Open Create Login and confirm Save/Cancel are fully visible; restore/resize the dashboard window and verify the layout reflows without overlapping controls.
- [ ] Where available, inspect at Windows display scaling 100%, 125% and 150%.
- [ ] Record results in `Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md`.

## H. Submission checks

- [ ] Compare Student and Academic Staff fields with the official application forms if the lecturer provides them; the uploaded assignment PDF did not include these forms.
- [ ] Confirm official credit and grade-classification policies. The optional demo graduate uses a separate 3-credit fictional programme solely to demonstrate the report; default BSc CS remains set to 120 credits.
- [ ] Remove or change demo passwords before any real-data use.
- [ ] Update this checklist with actual pass/fail results.
- [ ] Replace the ZIP's top-level folder name with the student's actual university index number.
- [ ] Submit the single ZIP folder through Canvas as instructed.

## Status summary

**Already confirmed:** XAMPP/phpMyAdmin, database schema import, ODBC connectivity, Debug x64 compilation, all three demo logins, logout/account switching.  
**Not yet confirmed:** actual visual rendering at multiple window sizes/DPI settings for this responsive revision, complete CRUD click-through, faculty grade workflow, student registration and duplicate prevention, report correctness, Release build, and institutional-policy matching.
