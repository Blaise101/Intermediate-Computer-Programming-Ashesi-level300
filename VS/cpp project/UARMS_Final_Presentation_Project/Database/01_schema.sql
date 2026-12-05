-- UARMS database schema. Run using MySQL 8.0+ with an account allowed to create databases.
CREATE DATABASE IF NOT EXISTS uarms
  CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

CREATE TABLE IF NOT EXISTS departments (
  department_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  code VARCHAR(20) NOT NULL UNIQUE,
  name VARCHAR(120) NOT NULL,
  description VARCHAR(500) NULL,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS programmes (
  programme_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  department_id BIGINT UNSIGNED NOT NULL,
  code VARCHAR(24) NOT NULL UNIQUE,
  name VARCHAR(150) NOT NULL,
  duration_years TINYINT UNSIGNED NOT NULL DEFAULT 4,
  required_credits SMALLINT UNSIGNED NOT NULL DEFAULT 120,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  CONSTRAINT fk_programmes_department FOREIGN KEY (department_id)
    REFERENCES departments(department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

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
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS students (
  person_id BIGINT UNSIGNED PRIMARY KEY,
  student_number VARCHAR(30) NOT NULL UNIQUE,
  programme_id BIGINT UNSIGNED NOT NULL,
  admission_date DATE NOT NULL,
  entry_year YEAR NOT NULL,
  status ENUM('Active','Inactive','Suspended','Graduated') NOT NULL DEFAULT 'Active',
  CONSTRAINT fk_students_person FOREIGN KEY (person_id)
    REFERENCES persons(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_students_programme FOREIGN KEY (programme_id)
    REFERENCES programmes(programme_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS faculty (
  person_id BIGINT UNSIGNED PRIMARY KEY,
  employee_number VARCHAR(30) NOT NULL UNIQUE,
  department_id BIGINT UNSIGNED NOT NULL,
  title VARCHAR(80) NOT NULL,
  hire_date DATE NOT NULL,
  status ENUM('Active','Inactive') NOT NULL DEFAULT 'Active',
  CONSTRAINT fk_faculty_person FOREIGN KEY (person_id)
    REFERENCES persons(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_faculty_department FOREIGN KEY (department_id)
    REFERENCES departments(department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS admin_staff (
  person_id BIGINT UNSIGNED PRIMARY KEY,
  employee_number VARCHAR(30) NOT NULL UNIQUE,
  department_id BIGINT UNSIGNED NULL,
  job_title VARCHAR(100) NOT NULL,
  hire_date DATE NOT NULL,
  status ENUM('Active','Inactive') NOT NULL DEFAULT 'Active',
  CONSTRAINT fk_admin_person FOREIGN KEY (person_id)
    REFERENCES persons(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_admin_department FOREIGN KEY (department_id)
    REFERENCES departments(department_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS users (
  user_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  person_id BIGINT UNSIGNED NOT NULL UNIQUE,
  username VARCHAR(60) NOT NULL UNIQUE,
  password_salt VARCHAR(80) NOT NULL,
  password_hash VARCHAR(100) NOT NULL,
  role ENUM('Admin','Faculty','Student') NOT NULL,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
  CONSTRAINT fk_users_person FOREIGN KEY (person_id)
    REFERENCES persons(person_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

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
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS courses (
  course_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  department_id BIGINT UNSIGNED NOT NULL,
  programme_id BIGINT UNSIGNED NULL,
  course_code VARCHAR(30) NOT NULL UNIQUE,
  title VARCHAR(180) NOT NULL,
  credits TINYINT UNSIGNED NOT NULL,
  level TINYINT UNSIGNED NOT NULL,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  CONSTRAINT fk_courses_department FOREIGN KEY (department_id)
    REFERENCES departments(department_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_courses_programme FOREIGN KEY (programme_id)
    REFERENCES programmes(programme_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT chk_course_credits CHECK (credits > 0)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS course_sections (
  section_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  course_id BIGINT UNSIGNED NOT NULL,
  semester_id BIGINT UNSIGNED NOT NULL,
  faculty_id BIGINT UNSIGNED NOT NULL,
  section_code VARCHAR(20) NOT NULL DEFAULT 'A',
  capacity SMALLINT UNSIGNED NOT NULL DEFAULT 40,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  UNIQUE KEY uq_course_section (course_id, semester_id, section_code),
  CONSTRAINT fk_sections_course FOREIGN KEY (course_id)
    REFERENCES courses(course_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_sections_semester FOREIGN KEY (semester_id)
    REFERENCES semesters(semester_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_sections_faculty FOREIGN KEY (faculty_id)
    REFERENCES faculty(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT chk_section_capacity CHECK (capacity > 0)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS enrollments (
  enrollment_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  student_id BIGINT UNSIGNED NOT NULL,
  section_id BIGINT UNSIGNED NOT NULL,
  enrolled_on DATE NOT NULL,
  status ENUM('Enrolled','Completed','Withdrawn') NOT NULL DEFAULT 'Enrolled',
  UNIQUE KEY uq_student_section (student_id, section_id),
  CONSTRAINT fk_enrollments_student FOREIGN KEY (student_id)
    REFERENCES students(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_enrollments_section FOREIGN KEY (section_id)
    REFERENCES course_sections(section_id) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS grades (
  grade_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  enrollment_id BIGINT UNSIGNED NOT NULL UNIQUE,
  letter_grade VARCHAR(3) NOT NULL,
  numeric_score DECIMAL(5,2) NOT NULL,
  grade_points DECIMAL(3,2) NOT NULL,
  feedback VARCHAR(1000) NULL,
  graded_by BIGINT UNSIGNED NULL,
  graded_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_grades_enrollment FOREIGN KEY (enrollment_id)
    REFERENCES enrollments(enrollment_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_grades_faculty FOREIGN KEY (graded_by)
    REFERENCES faculty(person_id) ON UPDATE CASCADE ON DELETE SET NULL,
  CONSTRAINT chk_grade_score CHECK (numeric_score BETWEEN 0 AND 100),
  CONSTRAINT chk_grade_points CHECK (grade_points BETWEEN 0 AND 4.00)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS fees (
  fee_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  student_id BIGINT UNSIGNED NOT NULL,
  semester_id BIGINT UNSIGNED NOT NULL,
  description VARCHAR(180) NOT NULL,
  amount DECIMAL(12,2) NOT NULL,
  due_date DATE NOT NULL,
  paid_amount DECIMAL(12,2) NOT NULL DEFAULT 0,
  status ENUM('Pending','Partially Paid','Paid','Cancelled') NOT NULL DEFAULT 'Pending',
  CONSTRAINT fk_fees_student FOREIGN KEY (student_id)
    REFERENCES students(person_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT fk_fees_semester FOREIGN KEY (semester_id)
    REFERENCES semesters(semester_id) ON UPDATE CASCADE ON DELETE RESTRICT,
  CONSTRAINT chk_fee_amount CHECK (amount >= 0 AND paid_amount >= 0 AND paid_amount <= amount)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS graduation_classifications (
  class_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  class_name VARCHAR(60) NOT NULL UNIQUE,
  min_cgpa DECIMAL(3,2) NOT NULL,
  sort_order TINYINT UNSIGNED NOT NULL,
  CONSTRAINT chk_class_cgpa CHECK (min_cgpa BETWEEN 0 AND 4.00)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS audit_logs (
  audit_id BIGINT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
  user_id BIGINT UNSIGNED NULL,
  action VARCHAR(100) NOT NULL,
  entity_name VARCHAR(80) NOT NULL,
  entity_key VARCHAR(100) NULL,
  details VARCHAR(1000) NULL,
  created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
  INDEX ix_audit_created_at (created_at),
  CONSTRAINT fk_audit_user FOREIGN KEY (user_id)
    REFERENCES users(user_id) ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE INDEX ix_students_programme ON students(programme_id);
CREATE INDEX ix_sections_semester ON course_sections(semester_id);
CREATE INDEX ix_enrollments_section_status ON enrollments(section_id, status);
CREATE INDEX ix_fees_student_status ON fees(student_id, status);
CREATE INDEX ix_users_role_active ON users(role, is_active);
