-- Fictional demonstration records. Change all default passwords before using real data.
USE uarms;

INSERT INTO departments (department_id, code, name, description)
VALUES (1, 'CS', 'Computer Science', 'Demonstration department')
ON DUPLICATE KEY UPDATE name=VALUES(name);

INSERT INTO programmes (programme_id, department_id, code, name, duration_years, required_credits, is_active)
VALUES (1, 1, 'BSC-CS', 'BSc Computer Science', 4, 120, TRUE)
ON DUPLICATE KEY UPDATE name=VALUES(name), required_credits=VALUES(required_credits);

INSERT INTO persons (person_id, first_name, last_name, other_names, email, phone, gender, date_of_birth, address)
VALUES
 (1, 'System', 'Administrator', NULL, 'admin@example.test', NULL, NULL, NULL, 'Demo record'),
 (2, 'Alex', 'Faculty', NULL, 'faculty@example.test', NULL, NULL, NULL, 'Demo record'),
 (3, 'Jordan', 'Student', NULL, 'student@example.test', NULL, NULL, NULL, 'Demo record')
ON DUPLICATE KEY UPDATE first_name=VALUES(first_name), last_name=VALUES(last_name);

INSERT INTO admin_staff (person_id, employee_number, department_id, job_title, hire_date, status)
VALUES (1, 'ADM-DEMO-001', 1, 'Academic Systems Administrator', '2025-01-01', 'Active')
ON DUPLICATE KEY UPDATE job_title=VALUES(job_title);

INSERT INTO faculty (person_id, employee_number, department_id, title, hire_date, status)
VALUES (2, 'FAC-DEMO-001', 1, 'Lecturer', '2025-01-01', 'Active')
ON DUPLICATE KEY UPDATE title=VALUES(title);

INSERT INTO students (person_id, student_number, programme_id, admission_date, entry_year, status)
VALUES (3, 'DEMO-CS-001', 1, '2025-09-01', 2025, 'Active')
ON DUPLICATE KEY UPDATE student_number=VALUES(student_number);

INSERT INTO semesters (semester_id, academic_year, term, starts_on, ends_on, is_current, is_active)
VALUES (1, '2026/2027', 'Semester 1', '2026-09-01', '2026-12-20', TRUE, TRUE)
ON DUPLICATE KEY UPDATE is_current=VALUES(is_current);

INSERT INTO courses (course_id, department_id, programme_id, course_code, title, credits, level, is_active)
VALUES
 (1, 1, 1, 'CS101', 'Introduction to Programming', 3, 100, TRUE),
 (2, 1, 1, 'CS203', 'Object-Oriented Programming', 3, 200, TRUE)
ON DUPLICATE KEY UPDATE title=VALUES(title);

INSERT INTO course_sections (section_id, course_id, semester_id, faculty_id, section_code, capacity, is_active)
VALUES (1, 1, 1, 2, 'A', 40, TRUE), (2, 2, 1, 2, 'A', 40, TRUE)
ON DUPLICATE KEY UPDATE faculty_id=VALUES(faculty_id);

INSERT INTO enrollments (enrollment_id, student_id, section_id, enrolled_on, status)
VALUES (1, 3, 1, '2026-09-02', 'Completed')
ON DUPLICATE KEY UPDATE status=VALUES(status);

INSERT INTO grades (grade_id, enrollment_id, letter_grade, numeric_score, grade_points, feedback, graded_by)
VALUES (1, 1, 'B+', 78.00, 3.30, 'Demonstration grade only', 2)
ON DUPLICATE KEY UPDATE letter_grade=VALUES(letter_grade), numeric_score=VALUES(numeric_score), grade_points=VALUES(grade_points);

INSERT INTO fees (fee_id, student_id, semester_id, description, amount, due_date, paid_amount, status)
VALUES (1, 3, 1, 'Demonstration semester fee', 1000.00, '2026-10-01', 500.00, 'Partially Paid')
ON DUPLICATE KEY UPDATE description=VALUES(description);

INSERT INTO graduation_classifications (class_id, class_name, min_cgpa, sort_order)
VALUES
 (1, 'Pass', 1.00, 1),
 (2, 'Third Class', 2.00, 2),
 (3, 'Second Class Lower', 2.50, 3),
 (4, 'Second Class Upper', 3.00, 4),
 (5, 'First Class', 3.60, 5)
ON DUPLICATE KEY UPDATE min_cgpa=VALUES(min_cgpa), sort_order=VALUES(sort_order);

-- Demo credentials: admin/Admin@12345, faculty/Faculty@12345, student/Student@12345.
-- These hashes are PBKDF2-HMAC-SHA1, 150000 iterations, 32-byte output.
INSERT INTO users (user_id, person_id, username, password_salt, password_hash, role, is_active)
VALUES
 (1, 1, 'admin', 'QURNSU5fU0FsdF8yMDI2IQ==', 'EHft8vlOPauFDtca1akulYkF0MNE8oTqifmkXz7mt7U=', 'Admin', TRUE),
 (2, 2, 'faculty', 'RkFDVUxUWV9TYWx0XzIwMjYh', 'eLY1/TnFveFsOYTZ7S8F+eA+M+BI01ksl/tptdSYLVo=', 'Faculty', TRUE),
 (3, 3, 'student', 'U1RVREVOVF9TYWx0XzIwMjYh', 'j3HYQuDSoRa+mRbEPr3PJNKI2Z35lujlSBI+CuoAbVw=', 'Student', TRUE)
ON DUPLICATE KEY UPDATE role=VALUES(role), is_active=TRUE;
