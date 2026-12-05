-- Read-only UARMS database verification queries for XAMPP / MariaDB.
USE uarms;

SELECT DATABASE() AS selected_database, VERSION() AS database_version, CURRENT_USER() AS connected_account;

SELECT COUNT(*) AS total_tables
FROM information_schema.tables
WHERE table_schema = DATABASE() AND table_type = 'BASE TABLE';

SELECT role, COUNT(*) AS active_login_count
FROM users
WHERE is_active = 1
GROUP BY role
ORDER BY role;

SELECT 'DEMO-CS-001' AS expected_student, COUNT(*) AS matching_records
FROM students WHERE student_number = 'DEMO-CS-001';

SELECT COUNT(*) AS active_current_sections
FROM course_sections cs
INNER JOIN semesters sem ON sem.semester_id = cs.semester_id
WHERE cs.is_active = 1 AND sem.is_active = 1 AND sem.is_current = 1;

SELECT COUNT(*) AS enrollments_without_student
FROM enrollments e LEFT JOIN students s ON s.person_id = e.student_id
WHERE s.person_id IS NULL;

SELECT COUNT(*) AS grades_without_enrollment
FROM grades g LEFT JOIN enrollments e ON e.enrollment_id = g.enrollment_id
WHERE e.enrollment_id IS NULL;

-- Optional presentation-data check. Returns one row if 04_presentation_demo_data.sql was imported.
SELECT x.student_number, x.programme, x.required_credits, x.cgpa, x.earned_credits,
       (SELECT gc.class_name FROM graduation_classifications gc
        WHERE x.cgpa >= gc.min_cgpa ORDER BY gc.min_cgpa DESC LIMIT 1) AS graduating_class
FROM (
    SELECT s.student_number, pr.name AS programme, pr.required_credits,
           ROUND(SUM(c.credits * g.grade_points) / NULLIF(SUM(c.credits), 0), 2) AS cgpa,
           SUM(CASE WHEN g.grade_points > 0 THEN c.credits ELSE 0 END) AS earned_credits
    FROM students s
    INNER JOIN programmes pr ON pr.programme_id = s.programme_id
    INNER JOIN enrollments e ON e.student_id = s.person_id AND e.status <> 'Withdrawn'
    INNER JOIN course_sections cs ON cs.section_id = e.section_id
    INNER JOIN courses c ON c.course_id = cs.course_id
    INNER JOIN grades g ON g.enrollment_id = e.enrollment_id
    WHERE s.student_number = 'DEMO-GRAD-001'
    GROUP BY s.person_id, s.student_number, pr.name, pr.required_credits
) AS x;
