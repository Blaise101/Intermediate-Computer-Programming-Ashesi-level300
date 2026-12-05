-- Consolidated schema + fictional demo data. Run as a MySQL administrator.
-- UARMS database schema. Run using MySQL 8.0+ with an account allowed to create databases.
CREATE DATABASE IF NOT EXISTS uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE uarms;

CREATE TABLE IF NOT EXISTS departments (
    department_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    code VARCHAR(20) NOT NULL UNIQUE,
    name VARCHAR(120) NOT NULL,
    description VARCHAR(500) NULL,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS programmes (
    programme_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    department_id BIGINT UNSIGNED NOT NULL,
    code VARCHAR(24) NOT NULL UNIQUE,
    name VARCHAR(150) NOT NULL,
    duration_years TINYINT UNSIGNED NOT NULL DEFAULT 4,
    required_credits SMALLINT UNSIGNED NOT NULL DEFAULT 120,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_programmes_department FOREIGN KEY (department_id) REFERENCES departments (department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS persons (
    person_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    first_name VARCHAR(80) NOT NULL,
    last_name VARCHAR(80) NOT NULL,
    other_names VARCHAR(120) NULL,
    email VARCHAR(160) NULL UNIQUE,
    phone VARCHAR(30) NULL,
    gender VARCHAR(30) NULL,
    date_of_birth DATE NULL,
    address VARCHAR(300) NULL,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS students (
    person_id BIGINT UNSIGNED PRIMARY KEY,
    student_number VARCHAR(30) NOT NULL UNIQUE,
    programme_id BIGINT UNSIGNED NOT NULL,
    admission_date DATE NOT NULL,
    entry_year YEAR NOT NULL,
    status ENUM(
        'Active',
        'Inactive',
        'Suspended',
        'Graduated'
    ) NOT NULL DEFAULT 'Active',
    CONSTRAINT fk_students_person FOREIGN KEY (person_id) REFERENCES persons (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_students_programme FOREIGN KEY (programme_id) REFERENCES programmes (programme_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS faculty (
    person_id BIGINT UNSIGNED PRIMARY KEY,
    employee_number VARCHAR(30) NOT NULL UNIQUE,
    department_id BIGINT UNSIGNED NOT NULL,
    title VARCHAR(80) NOT NULL,
    hire_date DATE NOT NULL,
    status ENUM('Active', 'Inactive') NOT NULL DEFAULT 'Active',
    CONSTRAINT fk_faculty_person FOREIGN KEY (person_id) REFERENCES persons (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_faculty_department FOREIGN KEY (department_id) REFERENCES departments (department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS admin_staff (
    person_id BIGINT UNSIGNED PRIMARY KEY,
    employee_number VARCHAR(30) NOT NULL UNIQUE,
    department_id BIGINT UNSIGNED NULL,
    job_title VARCHAR(100) NOT NULL,
    hire_date DATE NOT NULL,
    status ENUM('Active', 'Inactive') NOT NULL DEFAULT 'Active',
    CONSTRAINT fk_admin_person FOREIGN KEY (person_id) REFERENCES persons (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_admin_department FOREIGN KEY (department_id) REFERENCES departments (department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS users (
    user_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    person_id BIGINT UNSIGNED NOT NULL UNIQUE,
    username VARCHAR(60) NOT NULL UNIQUE,
    password_salt VARCHAR(80) NOT NULL,
    password_hash VARCHAR(100) NOT NULL,
    role ENUM('Admin', 'Faculty', 'Student') NOT NULL,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_users_person FOREIGN KEY (person_id) REFERENCES persons (person_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS semesters (
    semester_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    academic_year VARCHAR(20) NOT NULL,
    term VARCHAR(40) NOT NULL,
    starts_on DATE NOT NULL,
    ends_on DATE NOT NULL,
    is_current BOOLEAN NOT NULL DEFAULT FALSE,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    UNIQUE KEY uq_semester_year_term (academic_year, term),
    CONSTRAINT chk_semester_dates CHECK (ends_on >= starts_on)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS courses (
    course_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    department_id BIGINT UNSIGNED NOT NULL,
    programme_id BIGINT UNSIGNED NULL,
    course_code VARCHAR(30) NOT NULL UNIQUE,
    title VARCHAR(180) NOT NULL,
    credits TINYINT UNSIGNED NOT NULL,
    level TINYINT UNSIGNED NOT NULL,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_courses_department FOREIGN KEY (department_id) REFERENCES departments (department_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_courses_programme FOREIGN KEY (programme_id) REFERENCES programmes (programme_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_course_credits CHECK (credits > 0)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS course_sections (
    section_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    course_id BIGINT UNSIGNED NOT NULL,
    semester_id BIGINT UNSIGNED NOT NULL,
    faculty_id BIGINT UNSIGNED NOT NULL,
    section_code VARCHAR(20) NOT NULL DEFAULT 'A',
    capacity SMALLINT UNSIGNED NOT NULL DEFAULT 40,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    UNIQUE KEY uq_course_section (
        course_id,
        semester_id,
        section_code
    ),
    CONSTRAINT fk_sections_course FOREIGN KEY (course_id) REFERENCES courses (course_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_sections_semester FOREIGN KEY (semester_id) REFERENCES semesters (semester_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_sections_faculty FOREIGN KEY (faculty_id) REFERENCES faculty (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_section_capacity CHECK (capacity > 0)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS enrollments (
    enrollment_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id BIGINT UNSIGNED NOT NULL,
    section_id BIGINT UNSIGNED NOT NULL,
    enrolled_on DATE NOT NULL,
    status ENUM(
        'Enrolled',
        'Completed',
        'Withdrawn'
    ) NOT NULL DEFAULT 'Enrolled',
    UNIQUE KEY uq_student_section (student_id, section_id),
    CONSTRAINT fk_enrollments_student FOREIGN KEY (student_id) REFERENCES students (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_enrollments_section FOREIGN KEY (section_id) REFERENCES course_sections (section_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS grades (
    grade_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    enrollment_id BIGINT UNSIGNED NOT NULL UNIQUE,
    letter_grade VARCHAR(3) NOT NULL,
    numeric_score DECIMAL(5, 2) NOT NULL,
    grade_points DECIMAL(3, 2) NOT NULL,
    feedback VARCHAR(1000) NULL,
    graded_by BIGINT UNSIGNED NULL,
    graded_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_grades_enrollment FOREIGN KEY (enrollment_id) REFERENCES enrollments (enrollment_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_grades_faculty FOREIGN KEY (graded_by) REFERENCES faculty (person_id) ON UPDATE CASCADE ON DELETE SET NULL,
    CONSTRAINT chk_grade_score CHECK (
        numeric_score BETWEEN 0 AND 100
    ),
    CONSTRAINT chk_grade_points CHECK (
        grade_points BETWEEN 0 AND 4.00
    )
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS fees (
    fee_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id BIGINT UNSIGNED NOT NULL,
    semester_id BIGINT UNSIGNED NOT NULL,
    description VARCHAR(180) NOT NULL,
    amount DECIMAL(12, 2) NOT NULL,
    due_date DATE NOT NULL,
    paid_amount DECIMAL(12, 2) NOT NULL DEFAULT 0,
    status ENUM(
        'Pending',
        'Partially Paid',
        'Paid',
        'Cancelled'
    ) NOT NULL DEFAULT 'Pending',
    CONSTRAINT fk_fees_student FOREIGN KEY (student_id) REFERENCES students (person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_fees_semester FOREIGN KEY (semester_id) REFERENCES semesters (semester_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_fee_amount CHECK (
        amount >= 0
        AND paid_amount >= 0
        AND paid_amount <= amount
    )
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS graduation_classifications (
    class_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    class_name VARCHAR(60) NOT NULL UNIQUE,
    min_cgpa DECIMAL(3, 2) NOT NULL,
    sort_order TINYINT UNSIGNED NOT NULL,
    CONSTRAINT chk_class_cgpa CHECK (min_cgpa BETWEEN 0 AND 4.00)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS audit_logs (
    audit_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    user_id BIGINT UNSIGNED NULL,
    action VARCHAR(100) NOT NULL,
    entity_name VARCHAR(80) NOT NULL,
    entity_key VARCHAR(100) NULL,
    details VARCHAR(1000) NULL,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    INDEX ix_audit_created_at (created_at),
    CONSTRAINT fk_audit_user FOREIGN KEY (user_id) REFERENCES users (user_id) ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE = InnoDB;

CREATE INDEX ix_students_programme ON students (programme_id);

CREATE INDEX ix_sections_semester ON course_sections (semester_id);

CREATE INDEX ix_enrollments_section_status ON enrollments (section_id, status);

CREATE INDEX ix_fees_student_status ON fees (student_id, status);

CREATE INDEX ix_users_role_active ON users (role, is_active);

-- Fictional demonstration records. Change all default passwords before using real data.
USE uarms;

INSERT INTO
    departments (
        department_id,
        code,
        name,
        description
    )
VALUES (
        1,
        'CS',
        'Computer Science',
        'Demonstration department'
    )
ON DUPLICATE KEY UPDATE
    name = VALUES(name);

INSERT INTO
    programmes (
        programme_id,
        department_id,
        code,
        name,
        duration_years,
        required_credits,
        is_active
    )
VALUES (
        1,
        1,
        'BSC-CS',
        'BSc Computer Science',
        4,
        120,
        TRUE
    )
ON DUPLICATE KEY UPDATE
    name = VALUES(name),
    required_credits = VALUES(required_credits);

INSERT INTO
    persons (
        person_id,
        first_name,
        last_name,
        other_names,
        email,
        phone,
        gender,
        date_of_birth,
        address
    )
VALUES (
        1,
        'System',
        'Administrator',
        NULL,
        'admin@example.test',
        NULL,
        NULL,
        NULL,
        'Demo record'
    ),
    (
        2,
        'Alex',
        'Faculty',
        NULL,
        'faculty@example.test',
        NULL,
        NULL,
        NULL,
        'Demo record'
    ),
    (
        3,
        'Jordan',
        'Student',
        NULL,
        'student@example.test',
        NULL,
        NULL,
        NULL,
        'Demo record'
    )
ON DUPLICATE KEY UPDATE
    first_name = VALUES(first_name),
    last_name = VALUES(last_name);

INSERT INTO
    admin_staff (
        person_id,
        employee_number,
        department_id,
        job_title,
        hire_date,
        status
    )
VALUES (
        1,
        'ADM-DEMO-001',
        1,
        'Academic Systems Administrator',
        '2025-01-01',
        'Active'
    )
ON DUPLICATE KEY UPDATE
    job_title = VALUES(job_title);

INSERT INTO
    faculty (
        person_id,
        employee_number,
        department_id,
        title,
        hire_date,
        status
    )
VALUES (
        2,
        'FAC-DEMO-001',
        1,
        'Lecturer',
        '2025-01-01',
        'Active'
    )
ON DUPLICATE KEY UPDATE
    title = VALUES(title);

INSERT INTO
    students (
        person_id,
        student_number,
        programme_id,
        admission_date,
        entry_year,
        status
    )
VALUES (
        3,
        'DEMO-CS-001',
        1,
        '2025-09-01',
        2025,
        'Active'
    )
ON DUPLICATE KEY UPDATE
    student_number = VALUES(student_number);

INSERT INTO
    semesters (
        semester_id,
        academic_year,
        term,
        starts_on,
        ends_on,
        is_current,
        is_active
    )
VALUES (
        1,
        '2026/2027',
        'Semester 1',
        '2026-09-01',
        '2026-12-20',
        TRUE,
        TRUE
    )
ON DUPLICATE KEY UPDATE
    is_current = VALUES(is_current);

INSERT INTO
    courses (
        course_id,
        department_id,
        programme_id,
        course_code,
        title,
        credits,
        level,
        is_active
    )
VALUES (
        1,
        1,
        1,
        'CS101',
        'Introduction to Programming',
        3,
        100,
        TRUE
    ),
    (
        2,
        1,
        1,
        'CS203',
        'Object-Oriented Programming',
        3,
        200,
        TRUE
    )
ON DUPLICATE KEY UPDATE
    title = VALUES(title);

INSERT INTO
    course_sections (
        section_id,
        course_id,
        semester_id,
        faculty_id,
        section_code,
        capacity,
        is_active
    )
VALUES (1, 1, 1, 2, 'A', 40, TRUE),
    (2, 2, 1, 2, 'A', 40, TRUE)
ON DUPLICATE KEY UPDATE
    faculty_id = VALUES(faculty_id);

INSERT INTO
    enrollments (
        enrollment_id,
        student_id,
        section_id,
        enrolled_on,
        status
    )
VALUES (
        1,
        3,
        1,
        '2026-09-02',
        'Completed'
    )
ON DUPLICATE KEY UPDATE
    status = VALUES(status);

INSERT INTO
    grades (
        grade_id,
        enrollment_id,
        letter_grade,
        numeric_score,
        grade_points,
        feedback,
        graded_by
    )
VALUES (
        1,
        1,
        'B+',
        78.00,
        3.30,
        'Demonstration grade only',
        2
    )
ON DUPLICATE KEY UPDATE
    letter_grade = VALUES(letter_grade),
    numeric_score = VALUES(numeric_score),
    grade_points = VALUES(grade_points);

INSERT INTO
    fees (
        fee_id,
        student_id,
        semester_id,
        description,
        amount,
        due_date,
        paid_amount,
        status
    )
VALUES (
        1,
        3,
        1,
        'Demonstration semester fee',
        1000.00,
        '2026-10-01',
        500.00,
        'Partially Paid'
    )
ON DUPLICATE KEY UPDATE
    description = VALUES(description);

INSERT INTO
    graduation_classifications (
        class_id,
        class_name,
        min_cgpa,
        sort_order
    )
VALUES (1, 'Pass', 1.00, 1),
    (2, 'Third Class', 2.00, 2),
    (
        3,
        'Second Class Lower',
        2.50,
        3
    ),
    (
        4,
        'Second Class Upper',
        3.00,
        4
    ),
    (5, 'First Class', 3.60, 5)
ON DUPLICATE KEY UPDATE
    min_cgpa = VALUES(min_cgpa),
    sort_order = VALUES(sort_order);

-- Demo credentials: admin/Admin@12345, faculty/Faculty@12345, student/Student@12345.
-- These hashes are PBKDF2-HMAC-SHA1, 150000 iterations, 32-byte output.
INSERT INTO
    users (
        user_id,
        person_id,
        username,
        password_salt,
        password_hash,
        role,
        is_active
    )
VALUES (
        1,
        1,
        'admin',
        'QURNSU5fU0FsdF8yMDI2IQ==',
        'EHft8vlOPauFDtca1akulYkF0MNE8oTqifmkXz7mt7U=',
        'Admin',
        TRUE
    ),
    (
        2,
        2,
        'faculty',
        'RkFDVUxUWV9TYWx0XzIwMjYh',
        'eLY1/TnFveFsOYTZ7S8F+eA+M+BI01ksl/tptdSYLVo=',
        'Faculty',
        TRUE
    ),
    (
        3,
        3,
        'student',
        'U1RVREVOVF9TYWx0XzIwMjYh',
        'j3HYQuDSoRa+mRbEPr3PJNKI2Z35lujlSBI+CuoAbVw=',
        'Student',
        TRUE
    )
ON DUPLICATE KEY UPDATE
    role = VALUES(role),
    is_active = TRUE;