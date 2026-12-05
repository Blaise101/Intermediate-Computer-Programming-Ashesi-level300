# UARMS screen and action map

This map describes controls present in `VisualStudioProject/UARMS/Source/Forms.cpp`. It is an application guide, not a statement that every action has already passed a live click-through test. Use `ACCEPTANCE_TEST_PROCEDURE.md` to record actual results.

## Login screen

- **Sign in**: authenticates the username and password and opens the role-specific workspace.
- **Test database**: tests the configured MariaDB/ODBC connection and displays success or the database error.

## Admin workspace

### Left navigation sidebar

The Admin workspace uses a fixed navy sidebar below the top banner and three full-size visible content tabs (`Overview`, `Record management`, and `Academic reports`); there are no hidden tiny tabs. The **Persons** grid is the initial landing view. The sidebar switches the main content to the corresponding existing record or report screen; it does not create duplicate data-entry logic. The sidebar's selected destination is highlighted in teal.

- **Overview**: shows summary cards for active students, active faculty, active courses and pending/partially-paid fee records. Quick actions open Students, Courses or the Graduation list.
- **People & Access**: Persons, Students, Faculty, Admin staff and User accounts.
- **Academic Setup**: Departments, Programmes, Courses, Course sections and Semesters.
- **Records & Finance**: Enrollments, Grades, Fees and Graduation classes.
- **Reports**: Graduation list and Student transcript.
- **Top banner Logout**: signs out and returns to the login form.

### Record management screen

- **Entity selector**: selects the table-backed record type to view.
- **Add**: opens a form for a new record. For `Users`, the UI directs the operator to **Create login** to ensure passwords are salted and hashed.
- **Edit**: opens the selected row in the editor and saves the changed fields.
- **Deactivate / delete**: applies the configured safe action. For `Persons`, the final source version deactivates linked Student/Faculty/Admin Staff records and disables the linked login in one transaction; it retains the Person row and academic history. Other entities use their configured deactivation or deletion action.
- **Refresh**: reloads the selected entity grid.
- **Create login**: creates a login for a Person who already has an active Student, Faculty or Admin Staff role record. Password must be at least 10 characters.

### Academic reports screen

- **Report selector**: choose `Graduating students` or `Student transcript`.
- **Student number**: enter the student's number for a transcript lookup.
- **Run report**: executes the selected report and displays its rows.

## Faculty workspace

- **Refresh sections**: reloads sections assigned to the signed-in Faculty member.
- **Sections grid**: select a section to load its roster.
- **Roster grid**: select an enrolled/completed student record.
- **Grade / Numeric score / Feedback**: enter grade values. Valid letter grades are A, A-, B+, B, B-, C+, C, C-, D+, D and F; numeric score must be 0-100.
- **Save grade**: saves or updates a grade only where the enrollment belongs to a section assigned to the current Faculty member.

## Student workspace

### Course registration tab

- **Available sections grid**: lists eligible current-semester course sections with remaining seats.
- **Register for selected course**: registers the signed-in Student in the selected section.
- **Refresh courses**: reloads the student's available sections, transcript and fee data.

### My transcript tab

Displays the current Student's course history and grade details. The **Refresh transcript** button reloads the data.

### My fees tab

Displays the current Student's fee rows and calculated balance. The **Refresh fees** button reloads the data.

## All roles

- **Logout**: asks for confirmation, closes the current dashboard and returns to the login screen so another account can sign in.

## Notes

- A visible control is not proof that its database operation has passed. Complete the corresponding steps in `ACCEPTANCE_TEST_PROCEDURE.md`.
- The forms are generic data-entry forms; for linked records, create the Person first and reuse its generated `person_id` in the role record.
- The optional presentation seed file creates fictional records only.
