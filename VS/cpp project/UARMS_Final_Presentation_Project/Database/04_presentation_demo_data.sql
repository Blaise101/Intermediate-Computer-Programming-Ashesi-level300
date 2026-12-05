-- UARMS presentation data for MariaDB 10.11 / XAMPP.
-- OPTIONAL: Run this after 00_xampp_setup.sql.
-- Safe to run more than once. Uses clearly labelled DEMO records only.
-- Does not change the normal BSC-CS programme's 120-credit requirement.
-- Creates:
--   * a demo graduate who qualifies for the graduation report (3 demo credits)
--   * a faculty roster with the existing demo student in a live section
--   * another open course section the demo student can register for
-- These are fictional presentation records, not Ashesi academic records.

USE uarms;

-- Reuse the current active semester and seeded Computer Science department/faculty.
SET @demo_semester_id := (
    SELECT semester_id FROM semesters
    WHERE is_active = 1 AND is_current = 1
    ORDER BY semester_id DESC LIMIT 1
);
SET @demo_department_id := (SELECT department_id FROM departments WHERE code = 'CS' LIMIT 1);
SET @demo_faculty_id := (SELECT person_id FROM faculty WHERE employee_number = 'FAC-DEMO-001' LIMIT 1);
SET @demo_student_id := (SELECT person_id FROM students WHERE student_number = 'DEMO-CS-001' LIMIT 1);

-- A separate programme is used so no real/default graduation-credit policy is altered.
INSERT INTO programmes (department_id, code, name, duration_years, required_credits, is_active)
VALUES (@demo_department_id, 'BSC-CS-DEMO', 'BSc Computer Science - Demonstration Programme', 4, 3, 1)
ON DUPLICATE KEY UPDATE programme_id = LAST_INSERT_ID(programme_id), required_credits = 3, is_active = 1;
SET @demo_programme_id := LAST_INSERT_ID();

-- Fictional graduate.
INSERT INTO persons (first_name, last_name, other_names, email, phone, gender, date_of_birth, address)
VALUES ('Taylor', 'Graduate', 'Demo', 'demo.graduate@example.test', NULL, NULL, NULL, 'Fictional presentation record')
ON DUPLICATE KEY UPDATE person_id = LAST_INSERT_ID(person_id);
SET @demo_graduate_person_id := LAST_INSERT_ID();

INSERT INTO students (person_id, student_number, programme_id, admission_date, entry_year, status)
VALUES (@demo_graduate_person_id, 'DEMO-GRAD-001', @demo_programme_id, '2022-09-01', 2022, 'Active')
ON DUPLICATE KEY UPDATE programme_id = VALUES(programme_id), status = 'Active';

-- One completed three-credit course is sufficient for this deliberately small DEMO programme only.
INSERT INTO courses (department_id, programme_id, course_code, title, credits, level, is_active)
VALUES (@demo_department_id, @demo_programme_id, 'DEMO-GRAD-301', 'Demonstration Graduation Course', 3, 300, 1)
ON DUPLICATE KEY UPDATE course_id = LAST_INSERT_ID(course_id), title = VALUES(title), is_active = 1;
SET @demo_graduate_course_id := LAST_INSERT_ID();

INSERT INTO course_sections (course_id, semester_id, faculty_id, section_code, capacity, is_active)
VALUES (@demo_graduate_course_id, @demo_semester_id, @demo_faculty_id, 'DEMO-GRAD', 20, 1)
ON DUPLICATE KEY UPDATE section_id = LAST_INSERT_ID(section_id), faculty_id = VALUES(faculty_id), is_active = 1;
SET @demo_graduate_section_id := LAST_INSERT_ID();

INSERT INTO enrollments (student_id, section_id, enrolled_on, status)
VALUES (@demo_graduate_person_id, @demo_graduate_section_id, '2026-09-02', 'Completed')
ON DUPLICATE KEY UPDATE enrollment_id = LAST_INSERT_ID(enrollment_id), status = 'Completed';
SET @demo_graduate_enrollment_id := LAST_INSERT_ID();

INSERT INTO grades (enrollment_id, letter_grade, numeric_score, grade_points, feedback, graded_by, graded_at)
VALUES (@demo_graduate_enrollment_id, 'B+', 78.00, 3.30, 'Fictional presentation grade only', @demo_faculty_id, NOW())
ON DUPLICATE KEY UPDATE letter_grade = VALUES(letter_grade), numeric_score = VALUES(numeric_score),
    grade_points = VALUES(grade_points), feedback = VALUES(feedback), graded_by = VALUES(graded_by), graded_at = NOW();

-- Faculty roster practice course for the existing demo student.
INSERT INTO courses (department_id, programme_id, course_code, title, credits, level, is_active)
VALUES (@demo_department_id, 1, 'DEMO-REG-A', 'Registration and Grade Entry Practice A', 3, 200, 1)
ON DUPLICATE KEY UPDATE course_id = LAST_INSERT_ID(course_id), title = VALUES(title), is_active = 1;
SET @demo_reg_a_course_id := LAST_INSERT_ID();

INSERT INTO course_sections (course_id, semester_id, faculty_id, section_code, capacity, is_active)
VALUES (@demo_reg_a_course_id, @demo_semester_id, @demo_faculty_id, 'A', 1, 1)
ON DUPLICATE KEY UPDATE section_id = LAST_INSERT_ID(section_id), faculty_id = VALUES(faculty_id), capacity = 1, is_active = 1;
SET @demo_reg_a_section_id := LAST_INSERT_ID();

INSERT INTO enrollments (student_id, section_id, enrolled_on, status)
VALUES (@demo_student_id, @demo_reg_a_section_id, CURDATE(), 'Enrolled')
ON DUPLICATE KEY UPDATE enrollment_id = LAST_INSERT_ID(enrollment_id),
    status = IF(status = 'Withdrawn', 'Enrolled', status);

-- A second open section remains available to the demo student for the Register button demonstration.
INSERT INTO courses (department_id, programme_id, course_code, title, credits, level, is_active)
VALUES (@demo_department_id, 1, 'DEMO-REG-B', 'Course Registration Practice B', 3, 200, 1)
ON DUPLICATE KEY UPDATE course_id = LAST_INSERT_ID(course_id), title = VALUES(title), is_active = 1;
SET @demo_reg_b_course_id := LAST_INSERT_ID();

INSERT INTO course_sections (course_id, semester_id, faculty_id, section_code, capacity, is_active)
VALUES (@demo_reg_b_course_id, @demo_semester_id, @demo_faculty_id, 'A', 10, 1)
ON DUPLICATE KEY UPDATE section_id = LAST_INSERT_ID(section_id), faculty_id = VALUES(faculty_id), capacity = 10, is_active = 1;

-- Verify the expected sample rows after import.
SELECT 'Presentation demo data installed' AS result;
SELECT student_number, status FROM students WHERE student_number IN ('DEMO-CS-001', 'DEMO-GRAD-001') ORDER BY student_number;
SELECT course_code, title FROM courses WHERE course_code IN ('DEMO-GRAD-301', 'DEMO-REG-A', 'DEMO-REG-B') ORDER BY course_code;
