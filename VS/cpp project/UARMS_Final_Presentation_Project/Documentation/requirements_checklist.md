# CS313 assignment requirements and traceability

Source: `CS313 ICP Final Project(1).pdf`, pages 1-3. Status describes what is represented in this project archive; the Windows compile/run status remains pending on a Windows machine.

| Assignment requirement | Project implementation / evidence | Status |
|---|---|---|
| Model the system using UML Use Case and Class Diagrams | `UML_Diagrams/UARMS_UML.pdf`, individual PDF/SVG/DOT sources | Included |
| Identify Students, Faculty and Admin users | Role model and role-specific dashboards | Included |
| Use Student Admission and Academic Staff application forms to define classes | Person/Student/Faculty/AdminStaff models; exact forms were not supplied, fields are assumptions | Partial - source forms required for final matching |
| Demonstrate inheritance using Person base class | `Models.h`: abstract `Person`; `Student`, `Faculty`, `AdminStaff` derive from it | Included |
| Document attributes and class relationships | UML class diagram and `Documentation/architecture.md` | Included |
| Explain how users interact with the system | Role workflows in `Documentation/user_workflows.md` | Included |
| Implement in Console C++ or Visual C++ Windows Application | C++/CLI Windows Forms Visual Studio solution | Source included; Windows build pending |
| MySQL tables for students, faculty, admin staff, departments, programmes, courses, grades, fees and other needed data | `Database/01_schema.sql` | Included |
| Connect C++ application to MySQL | .NET `System.Data.Odbc` in `Database.cpp`, config INI | Included; integration run pending |
| CRUD Create, Read, Update, Delete | Admin record-management UI; parameterized generic CRUD; safe deactivation for linked records | Included in source; Windows test pending |
| Transcript report | Student transcript view and Admin transcript lookup | Included in source; Windows test pending |
| Graduating list with name, GPA and graduating class | `ReportService::GetGraduationList`, programme credit thresholds and classification table | Included in source; policy values require confirmation |
| Handle 10,000+ students | Indexed primary/foreign keys, role-scoped queries, server-side MySQL filters; no 10k load test performed | Design addressed; performance test pending |
| Prevent unauthorized grade access | Role-based tabs; faculty grade SQL checks assigned faculty; student identity filters own records | Implemented in source; security test pending |
| Define user roles | `users.role` enum: Admin, Faculty, Student | Included |
| Handle deleting courses with existing enrolments | `RESTRICT` foreign keys and `is_active` soft deactivation | Included |
| UML diagrams PDF | Combined PDF in UML folder | Included |
| Database diagram | ER diagram in UML folder | Included |
| C++ source including all files | Visual Studio project files and source/header tree | Included |
| MySQL backup/recreation scripts | schema, sample seed, application-user script | Included |
| Brief report with challenges and solutions | `Reports/Project_Report.md` and PDF | Included |
| All project files in one index-number folder and compressed | This archive uses `UARMS_IndexNumber_Project`; rename parent folder to the student's actual index number before final Canvas upload | Rename required |

## Submission dates in the brief

- Submission deadline: 7 December 2026.
- Presentations: 8-11 December 2026.
