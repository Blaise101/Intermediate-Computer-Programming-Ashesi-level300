# CS313 Semester Project Report

## Design and Implementation of a University Academic Record Management System (UARMS)

### 1. Introduction

The project designs a desktop-based University Academic Record Management System for handling student and staff records, semester course registration, grades, fees and academic reports. The system is intended to improve on a paper-based academic record process through a C++ Windows application connected to a relational database.

### 2. System analysis and design

The system is modelled using UML Use Case, Class and Database/ER diagrams. The abstract `Person` class is the required common base class for `Student`, `Faculty` and `AdminStaff`. The derived classes share identity/contact data and add role-specific fields. A `UserSession` object carries the authenticated account and the derived person profile.

The database has 15 tables: `persons`, `students`, `faculty`, `admin_staff`, `users`, `departments`, `programmes`, `semesters`, `courses`, `course_sections`, `enrollments`, `grades`, `fees`, `graduation_classifications` and `audit_logs`. Foreign keys preserve relationships and restrictive delete rules protect records referenced by academic history.

### 3. Implementation

The desktop client is implemented in C++/CLI Windows Forms in Visual Studio 2022 and targets .NET Framework 4.8, x64. Database connectivity uses `System::Data::Odbc` and the 64-bit MariaDB Connector/ODBC driver for XAMPP's MariaDB service.

The application provides three role-specific workspaces:

- **Admin:** a persistent left sidebar groups Overview, People & Access, Academic Setup, Records & Finance and Reports. Overview contains summary cards and quick actions. The Persons grid remains the initial landing screen. Record management supports Add, Edit, Deactivate / delete, Refresh and secure login creation; the report workspace provides academic transcript and graduation reports.
- **Faculty:** assigned course sections, roster viewing, grade entry and grade updates.
- **Student:** current-semester course registration, academic transcript and fee balance views.

\newpage

The Windows Forms layout uses a reserved header/workspace/status shell, visible page tabs, a scrollable Admin navigation menu, and dedicated TableLayoutPanel rows for Admin record/report toolbars, Faculty section/roster/grade regions, and Student registration/transcript/fee toolbars and grids. Action toolbars wrap when needed, grids scroll horizontally for wide records, and the Create Login dialog leaves a safe margin around its buttons at elevated DPI. The layout is DPI-aware and is designed for desktop windows at least 920 x 640 logical pixels.

All roles have Logout/account switching. Passwords are stored as salted PBKDF2 hashes rather than plaintext. SQL statements use ODBC parameters for user-supplied values.

### 4. Database and academic workflows

Course registration checks student status, section/course/semester activity, programme eligibility, previous enrolments and available capacity. It uses a transaction around the capacity check and insert. A unique student/section key also protects against duplicate registrations.

Faculty grade entry verifies that the target enrolment belongs to a section assigned to the authenticated faculty member. Student transcript and fee queries are scoped to the authenticated student's person ID. Admin reports include a transcript lookup by student number and a graduating list with CGPA, earned credits, required credits and classification.

### 5. Challenges encountered and solutions

**XAMPP database selection:** The first phpMyAdmin import was run while `test` was selected. The database was then explicitly selected as `uarms`, and the student confirmed all 15 tables appeared in the correct schema.

**ODBC driver and Windows Application Control:** The Windows system initially lacked MariaDB ODBC. After installing the 64-bit driver, Code Integrity events blocked `maodbc.dll` while Smart App Control was On. The student reported that ODBC connectivity worked after Smart App Control was switched Off. This is recorded as an environment/security issue; the application archive does not include the driver DLL.

**Missing .NET targeting pack:** Visual Studio lacked .NET Framework 4.8 reference assemblies. Installing the Developer Pack/Targeting Pack resolved the prerequisite.

**C++/CLI compiler and linker errors:** The helper class was renamed to `PasswordSecurity`; Windows Forms enum references were explicitly qualified; the startup function was changed to the Windows GUI `wWinMain` entry point; and logout uses C++/CLI deterministic destruction (`delete dashboard`) rather than a direct `Dispose()` call. The student subsequently reported a successful Debug | x64 build and working logout/account switching.

\newpage

### 6. Testing status

The student reported the following tests successful on 25 November 2026:

- MariaDB ODBC connection to version 10.11.16, database `uarms`, authenticated as `uarms_app@localhost`.
- Visual Studio Debug | x64 build: one project succeeded and zero failed.
- Admin, Faculty and Student demo logins.
- Logout and account switching.

The student reported a successful Debug | x64 build and preflight for the prior package. This responsive layout revision changes the Windows Forms source after that report and has not been compiled or rendered in this packaging environment. Rebuild Debug | x64 after extracting this revision, then complete `Documentation/UI_LAYOUT_AND_RESIZE_TESTS.md` and the functional acceptance procedure on the target Windows computer. The report does not claim that this revision's build, visual rendering, CRUD click-through, grade workflow, registration, report correctness or Release build have passed.

### 7. Assumptions and limitations

The uploaded assignment brief refers to Student Admission and Academic Staff application forms, but those forms were not part of the provided PDF. The form fields in the model are therefore documented assumptions pending the official forms.

The default sample BSc Computer Science programme is configured for 120 required credits. The optional presentation SQL creates a separate fictional programme with a 3-credit requirement and a sample graduate so the graduation report can be demonstrated. Grade-point mappings and class thresholds are configurable demonstration values and must not be represented as official Ashesi policy without confirmation.

The prototype is not a production student-information system. It does not include MFA, SSO, self-service password reset, payment processing or production-grade audit reporting. A performance benchmark with 10,000+ records remains to be completed; indexing and BIGINT identifiers are design provisions, not proof of benchmark performance.

### 8. Conclusion

The project package contains the Visual Studio solution and source, MariaDB/XAMPP scripts, UML and ER diagrams, a project report, setup instructions, error history and acceptance-test procedures. The student has confirmed that database connectivity, Debug | x64 compilation, all three demo logins and logout/account switching work on the target Windows environment. The remaining acceptance tests and official institutional-policy checks are clearly listed for completion before submission.
