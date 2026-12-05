# UARMS - Presentation Guide

## Suggested 6-8 minute demonstration

### 1. Introduce the system

UARMS is a desktop academic record management prototype implemented in C++/CLI Windows Forms with a MariaDB backend. It supports Admin, Faculty and Student roles. The UML and database diagrams are in `UML_Diagrams/`.

### 2. Explain the object-oriented design

Open `UML_Diagrams/class_diagram.pdf`. Explain that `Person` is the abstract base class and `Student`, `Faculty` and `AdminStaff` inherit shared identity/contact details while adding role-specific attributes. The login service creates the corresponding derived profile based on the authenticated role.

### 3. Demonstrate the database

Open phpMyAdmin and select `uarms`. Show the 15 tables and explain that foreign keys protect relationships between people, programmes, courses, sections, enrollments, grades and fees. The ER diagram is `UML_Diagrams/database_erd.pdf`.

### 4. Admin workspace

Log in as Admin. The workspace opens on the Persons grid with a navy left sidebar. Briefly show **Overview**, including the active-student, faculty, course and open-fee summary cards. Explain that the sidebar groups destinations into People & Access, Academic Setup, Records & Finance and Reports.

Click **Persons** or **Students** in the sidebar and point out the real record-management action buttons:

- **Add** - opens a form and creates a record.
- **Edit** - edits the selected row.
- **Deactivate / delete** - applies the configured operation after confirmation.
- **Refresh** - reloads the selected entity.
- **Create login** - creates a login for an existing active role record using the password salt/hash workflow.

Then click **Student transcript** in the sidebar, enter `DEMO-CS-001`, and click **Run report**. Click **Graduation list** and click **Run report**. If the optional presentation SQL has been imported, `DEMO-GRAD-001` should appear in the graduating list.

### 5. Faculty workspace

Log out and sign in as Faculty. Open **My teaching**, select a section and show the roster. Select a student, enter a valid grade letter (for example `B+`) and numeric score (for example `78`), then click **Save grade**. Explain that the service checks the enrollment belongs to a section assigned to the signed-in faculty member.

### 6. Student workspace

Log out and sign in as Student. Open **Course registration**, select an available section and click **Register**. Open **My transcript** and **My fees** to show the student's own academic and fee information. Explain that the service checks active student status, current semester, programme eligibility, duplicate enrolments and section capacity.

### 7. Close with security and integrity

Explain that user roles restrict workspaces; course and section records can be deactivated rather than physically deleted when academic history may refer to them; foreign keys restrict destructive changes; and the registration service uses a transaction around eligibility and capacity checks.

## Demo credentials

| Role | Username | Password |
|---|---|---|
| Admin | `admin` | `Admin@12345` |
| Faculty | `faculty` | `Faculty@12345` |
| Student | `student` | `Student@12345` |

All records and credentials are fictional demo data. Do not use them with real student records.

## Before the presentation

1. Start XAMPP Apache and MySQL/MariaDB.
2. Run `Scripts/test_odbc_connection.ps1` from the project root.
3. Open `VisualStudioProject/UARMS.sln`, choose **Debug | x64**, then press **Ctrl+F5**.
4. Import `Database/04_presentation_demo_data.sql` once from phpMyAdmin with `uarms` selected if you want the demo graduate and registration scenario.
5. Keep the three demo passwords available.

## Honest scope statement

The graduation demonstration uses a separate fictional programme with a 3-credit requirement so the report can be shown. The standard `BSC-CS` programme remains configured for 120 credits. Do not describe the demo threshold or sample grade classification as official Ashesi policy without confirmation.
