# System features and user workflows

## Admin staff / Administrator

1. Sign in using an enabled account with the Admin role.
2. Create a Person record for a new student or staff member.
3. Use the generated `person_id` to create the Student, Faculty or Admin Staff specialization record with its programme/department details.
4. Use **Create login** to link the Person to a username, password hash and role.
5. Maintain Departments, Programmes, Semesters, Courses, Course Sections, Enrollments, Fees, Users and Graduation Classes using the record-management tab.
6. Use **Academic reports** to generate the graduation list or retrieve a transcript using a student number.

The application uses safe deactivation for linked academic rows. An Admin should not physically remove historical enrolments or courses that students have already taken.

## Student

1. Sign in using a Student account linked to the Student's Person record.
2. View available Course Sections for the current active Semester.
3. Select a section and choose **Register**. The service checks that the student is Active, the semester and section are current/active, the section has capacity and the student is not already registered.
4. View the student's transcript and fee balances. The query is filtered by the authenticated `person_id`, so the student does not enter another student's ID.

## Faculty member

1. Sign in using a Faculty account linked to a Faculty Person record.
2. View only sections assigned to that faculty person ID.
3. Select a section to load the enrolled/completed student roster.
4. Select one student, enter a letter grade, numeric score and optional feedback, then choose **Save grade**.
5. The grade service checks the section assignment again in the database before inserting/updating the grade.

## Report behaviour

- Transcript rows contain academic year, term, course code/title, credits, letter grade, score and grade points.
- The graduation report computes weighted CGPA from graded course credits, sums credits passed with grade points greater than zero, checks the programme's required credits, and maps CGPA to the highest matching configured graduation class.
- The sample graduation rules are placeholders. Official academic regulations must replace them before real use.
