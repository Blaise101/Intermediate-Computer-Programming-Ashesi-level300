# Manual Acceptance Test Procedure

Use this procedure with the running Windows application. Record screenshots of successful results if your lecturer asks for evidence.

## Test 0 - Admin sidebar navigation and Overview

1. Log in as `admin`.
2. Confirm the top banner, Logout button, navy left sidebar, Persons grid and bottom status bar are visible.
3. Confirm the initial grid contains the Persons columns (`person_id`, `first_name`, `last_name`, `other_names`, `email`, `phone`, `gender`, `date_of_birth`, `address`).
4. Click **Overview** and confirm the four summary cards appear.
5. Use **Manage students**, **Manage courses** and **Open academic reports** to confirm the quick actions navigate to their intended screens.
6. Click each sidebar destination under People & Access, Academic Setup, Records & Finance and Reports. Confirm the matching table/report screen opens and the active item is highlighted.
7. Confirm the bottom status bar updates as you navigate.

**Expected:** Every sidebar item navigates to the existing record or report screen. The Persons page remains the initial Admin landing view; no database records are modified by simply navigating.

## Test 1 - Admin creates a person

1. Log in as `admin`.
2. Confirm the Admin workspace opens on the **Persons** grid with the left sidebar visible.
3. In the sidebar, click **Persons** if another section is selected.
4. Click **Add** in the record toolbar and enter first name, last name and a unique demo email. Optional fields may be left blank.
5. Click **Save record**.
6. Confirm the new row appears. Record the generated `person_id`.
7. Click **Overview** in the sidebar and confirm the summary cards appear. Use **Manage students** or **Manage courses** to confirm the Overview quick actions navigate to the correct sections.

**Expected:** One new person row appears and can be selected for editing.

## Test 2 - Admin creates a student role record and login

1. Click **Students** in the left sidebar and click **Add** in the record toolbar.
2. Enter the Person ID from Test 1, a unique student number, programme ID, admission date (`YYYY-MM-DD`), entry year and `Active` status.
3. Save and confirm the Student row appears.
4. Click **Create login**.
5. Enter the Person ID, a unique username, role `Student` and a password with at least 10 characters.
6. Confirm the login is added under **Users**.
7. Log out and test the new student login.

**Expected:** The new Student account enters the Student workspace. A login cannot be created unless the person has an active role record.

## Test 3 - Faculty saves a grade

1. Log in as `faculty`.
2. Open **My teaching** and select a section assigned to that Faculty account.
3. Select an enrollment from the roster.
4. Enter a valid letter grade and numeric score between 0 and 100.
5. Click **Save grade**.
6. Log in as the corresponding Student and inspect **My transcript**.

**Expected:** Grade is saved only for a roster enrollment belonging to a section assigned to the current Faculty user. The Student transcript displays the saved course grade.

## Test 4 - Student registers for a course

1. Log in as `student`.
2. Open **Course registration**.
3. Select an available course section and click **Register**.
4. Refresh the list.

**Expected:** A success message appears; the same course section no longer appears as available. A second enrollment for the same student/course/semester is rejected by the application/database rules.

## Test 5 - Transcript and graduation reports

1. Log in as `admin` and click **Graduation list** or **Student transcript** in the left sidebar.
2. For **Student transcript**, enter `DEMO-CS-001` in the student-number field and click **Run report**.
3. Click **Graduation list** in the sidebar and click **Run report**.

**Expected:** The transcript report displays course-level records. The graduating list includes eligible students only. After importing the optional presentation SQL, `DEMO-GRAD-001` should appear with a demo CGPA of 3.30, 3 earned credits, and the configured `Second Class Upper` label.

## Test 6 - Account switching

1. Log in as Admin and click **Logout**.
2. Log in as Faculty and click **Logout**.
3. Log in as Student and click **Logout**.

**Expected:** Each logout returns to the login window without closing the whole program.

## Result recording

| Test | Pass / Fail | Notes / screenshot filename |
|---|---|---|
| Admin sidebar and Overview navigation | | |
| Admin create/edit | | |
| Admin create role/login | | |
| Faculty roster/grade | | |
| Student registration | | |
| Student transcript/fees | | |
| Admin transcript report | | |
| Graduation report | | |
| Logout/account switching | | |
