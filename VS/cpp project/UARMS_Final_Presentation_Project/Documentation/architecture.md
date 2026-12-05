# System architecture and design

## Architecture overview

UARMS is a three-layer desktop application:

1. **Presentation layer:** C++/CLI Windows Forms login and role dashboards.
2. **Service layer:** authentication, academic workflows, CRUD policy and report queries.
3. **Data layer:** parameterized .NET `System.Data.Odbc` commands to a MySQL 8 database.

The Visual Studio solution targets x64, MSVC v143, C++/CLI and .NET Framework 4.8. MySQL Connector/ODBC is a separately installed runtime prerequisite. No third-party C++ database library is copied into the project.

## Main classes and OOP

- `Person` is an abstract base class containing common identity/contact details and a virtual role-description method.
- `Student : Person` adds student number, programme, admission date and student status.
- `Faculty : Person` adds employee number, department, title and staff status.
- `AdminStaff : Person` adds employee number, department, job title and staff status.
- `UserSession` represents the authenticated identity and role for one application session and stores the matching derived `Person` profile. The dashboard calls the virtual `GetRoleDescription()` method through the base-class reference, demonstrating runtime polymorphism.
- `Database` centralizes connection creation and parameterized query/execute/scalar operations.
- `Security` owns salt generation, PBKDF2 password hashing and verification.
- `AuthService` authenticates enabled users.
- `AcademicService` implements enrolment, transcript, fees, faculty sections, roster and grade workflows.
- `ReportService` generates transcript and graduating-student datasets.
- `EntitySpec`, `FieldSpec` and `AdminCrudService` provide metadata-driven CRUD for the approved admin entities.
- `LoginForm`, `DashboardForm`, `RecordEditorForm` and `LoginCreationForm` implement the desktop UI.

## Relationships

- Every Student, Faculty and AdminStaff row references exactly one Person row. These are specialization records; the common name/contact data is stored once.
- Each Programme belongs to a Department. A Student is enrolled in one Programme.
- Each Course belongs to a Department and may be associated with a Programme.
- A CourseSection connects one Course, one Semester and one assigned Faculty member.
- Students and CourseSections have a many-to-many relationship resolved by Enrollments.
- Each Enrollment can have at most one Grade record. Grade records who assigned the result through `graded_by`.
- Each Fee belongs to one Student and one Semester.
- Each Person can have at most one User login. The User has one of the roles Admin, Faculty or Student.
- AuditLogs can record the user who initiated an action.

## Data integrity choices

- MySQL InnoDB foreign keys use `ON DELETE RESTRICT` for records that may be part of academic history.
- Admin UI uses soft deactivation for Departments, Programmes, Students, Faculty, AdminStaff, Semesters, Courses, Sections, Users and Fees. Enrollments are marked Withdrawn rather than physically erased.
- Enrolments have a unique `(student_id, section_id)` constraint to prevent duplicate registration. Student registration also checks that the same course is not already selected in another section in that semester. Registration locks the selected section row in a serializable transaction while checking capacity, preventing concurrent registrations from exceeding the section limit.
- Grade has a unique `enrollment_id`, so one enrollment cannot acquire multiple current grade rows.
- ODBC placeholders (`?`) are used for values. Table and column identifiers come only from hard-coded entity specifications, not user-supplied SQL.

## Scalability considerations

The database uses BIGINT identities, indexed foreign keys, lookup indexes for student programme, section semester, section enrolment status, fees by student/status and user role/status. Dashboards use filtered queries rather than loading every table into memory. This is a design response to the 10,000+ student challenge; no 10,000-record benchmark was executed in this environment.
