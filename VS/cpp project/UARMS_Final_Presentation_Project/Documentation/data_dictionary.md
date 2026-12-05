# MySQL data dictionary

| Table | Purpose | Primary / important foreign keys |
|---|---|---|
| persons | Shared identity/contact data | `person_id` |
| users | Login credentials and role | `user_id`; `person_id` -> persons |
| departments | Academic/admin departments | `department_id` |
| programmes | Programmes and required credits | `programme_id`; `department_id` -> departments |
| students | Student-specific admission record | `person_id` -> persons; `programme_id` -> programmes |
| faculty | Faculty employment record | `person_id` -> persons; `department_id` -> departments |
| admin_staff | Admin employment record | `person_id` -> persons; `department_id` -> departments |
| semesters | Academic periods | `semester_id` |
| courses | Course catalogue | `course_id`; department and optional programme FKs |
| course_sections | A course offering in a semester assigned to faculty | `section_id`; course, semester and faculty FKs |
| enrollments | Student registration in a section | `enrollment_id`; student and section FKs; unique student/section |
| grades | Final grade and grade-point data | `grade_id`; unique `enrollment_id`; `graded_by` -> faculty |
| fees | Student charges and payment balances | `fee_id`; student and semester FKs |
| graduation_classifications | CGPA-to-class boundaries | `class_id`; unique class name |
| audit_logs | Record of system actions | `audit_id`; optional `user_id` -> users |

## Referential integrity policy

Core academic history FKs use `ON DELETE RESTRICT`, preventing removal of a parent row when children still reference it. The interface deactivates records where possible. `enrollments` use a unique key to prevent duplicate student-section registrations. `grades.enrollment_id` is unique to keep one current grade record per enrollment.
