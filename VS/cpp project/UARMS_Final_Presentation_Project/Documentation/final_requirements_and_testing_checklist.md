# Final requirements and delivery checklist

Use `FINAL_READINESS_CHECKLIST.md` as the primary live status record. This file is a compact assignment traceability summary.

## Assignment deliverables included

- [x] Requirements analysis and system description.
- [x] UML Use Case diagram (PDF and editable DOT/SVG).
- [x] UML Class diagram with attributes/relationships (PDF and editable DOT/SVG).
- [x] Database ER diagram (PDF and editable DOT/SVG).
- [x] Person base class and Student, Faculty, AdminStaff inheritance in C++.
- [x] Visual Studio 2022 C++/CLI solution/source/header files.
- [x] XAMPP/MariaDB schema, sample records and application-user script.
- [x] CRUD service and Admin interface controls.
- [x] Faculty roster/grade-entry workspace.
- [x] Student course registration, transcript and fee workspace.
- [x] Transcript and graduation-list report queries.
- [x] HOW_TO_RUN, project report, data dictionary, known-error history and presentation guide.

## Student-confirmed environment milestones

- [x] XAMPP/phpMyAdmin running; all 15 tables visible under `uarms`.
- [x] MariaDB ODBC 3.2 64-bit installed; ODBC test succeeded against MariaDB 10.11.16.
- [x] Visual Studio Debug | x64 build succeeded: 1 succeeded, 0 failed (on the prior working copy).
- [x] Admin, Faculty and Student logins succeeded.
- [x] Logout/account switching succeeded.

## Final source and acceptance gates

- [ ] Rebuild the final archive's source in Debug | x64 (the Person deactivation transaction was refined after the previously confirmed build).
- [ ] Build Release | x64.
- [ ] Test Admin create/edit/deactivate and login-creation actions.
- [ ] Test Student course registration, duplicate prevention and own-data views.
- [ ] Test Faculty roster and grade entry, including unauthorized-section rejection.
- [ ] Verify transcript and graduation reports using the optional fictional demo dataset.
- [ ] Run the 10,000+ student performance benchmark if time/resources permit.
- [ ] Confirm actual official student/staff form fields and grading/classification policies with the lecturer/institution.

## Before Canvas upload

- [ ] Update the live pass/fail statuses in `FINAL_READINESS_CHECKLIST.md`.
- [ ] Replace the top-level template folder name with your exact university index number.
- [ ] Keep the complete folder and compress it as one ZIP.
- [ ] Submit through Canvas as required by the assignment.

The admission/staff application forms were not included in the uploaded assignment PDF. The sample graduation data and grade thresholds are demonstration assumptions and must not be described as official Ashesi policy.
