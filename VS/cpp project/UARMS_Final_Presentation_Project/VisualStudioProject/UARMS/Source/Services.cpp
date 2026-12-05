#include "..\Include\UARMS\Services.h"
#include "..\Include\UARMS\Database.h"
#include "..\Include\UARMS\Security.h"
using namespace UARMS;
using namespace System::Collections::Generic;
using namespace System::Globalization;

static void PopulatePerson(Person^ person, DataRow^ row) {
    person->PersonId = Convert::ToInt64(row["person_id"]);
    person->FirstName = Convert::ToString(row["first_name"]);
    person->LastName = Convert::ToString(row["last_name"]);
    person->OtherNames = row->IsNull("other_names") ? "" : Convert::ToString(row["other_names"]);
    person->Email = row->IsNull("email") ? "" : Convert::ToString(row["email"]);
    person->Phone = row->IsNull("phone") ? "" : Convert::ToString(row["phone"]);
    person->Gender = row->IsNull("gender") ? "" : Convert::ToString(row["gender"]);
    person->DateOfBirth = row->IsNull("date_of_birth") ? DateTime::MinValue : Convert::ToDateTime(row["date_of_birth"]);
    person->Address = row->IsNull("address") ? "" : Convert::ToString(row["address"]);
}

UserSession^ AuthService::Login(String^ username, String^ password) {
    if (String::IsNullOrWhiteSpace(username) || String::IsNullOrEmpty(password))
        throw gcnew ArgumentException("Enter both username and password.");
    DataTable^ rows = Database::Query(
        "SELECT u.user_id, u.person_id, u.username, u.role, u.password_salt, u.password_hash, "
        "CONCAT_WS(' ', p.first_name, NULLIF(p.other_names,''), p.last_name) AS full_name, "
        "p.first_name, p.last_name, p.other_names, p.email, p.phone, p.gender, p.date_of_birth, p.address, "
        "s.student_number, s.programme_id, s.admission_date, s.status AS student_status, pr.name AS programme_name, "
        "f.employee_number AS faculty_employee_number, f.department_id AS faculty_department_id, f.title AS faculty_title, "
        "f.hire_date AS faculty_hire_date, f.status AS faculty_status, "
        "a.employee_number AS admin_employee_number, a.department_id AS admin_department_id, a.job_title AS admin_job_title, "
        "a.hire_date AS admin_hire_date, a.status AS admin_status "
        "FROM users u INNER JOIN persons p ON p.person_id=u.person_id "
        "LEFT JOIN students s ON s.person_id=p.person_id LEFT JOIN programmes pr ON pr.programme_id=s.programme_id "
        "LEFT JOIN faculty f ON f.person_id=p.person_id LEFT JOIN admin_staff a ON a.person_id=p.person_id "
        "WHERE u.username=? AND u.is_active=1 AND ("
        "(u.role='Student' AND EXISTS (SELECT 1 FROM students sx WHERE sx.person_id=u.person_id AND sx.status='Active')) OR "
        "(u.role='Faculty' AND EXISTS (SELECT 1 FROM faculty fx WHERE fx.person_id=u.person_id AND fx.status='Active')) OR "
        "(u.role='Admin' AND EXISTS (SELECT 1 FROM admin_staff ax WHERE ax.person_id=u.person_id AND ax.status='Active'))) LIMIT 1",
        gcnew array<Object^>{ username->Trim() });
    if (rows->Rows->Count != 1) return nullptr;
    DataRow^ row = rows->Rows[0];
    if (!PasswordSecurity::VerifyPassword(password, Convert::ToString(row["password_salt"]), Convert::ToString(row["password_hash"])))
        return nullptr;

    String^ role = Convert::ToString(row["role"]);
    Person^ profile = nullptr;
    if (role == "Student") {
        Student^ student = gcnew Student();
        PopulatePerson(student, row);
        student->StudentNumber = Convert::ToString(row["student_number"]);
        student->ProgrammeId = Convert::ToInt64(row["programme_id"]);
        student->ProgrammeName = Convert::ToString(row["programme_name"]);
        student->AdmissionDate = Convert::ToDateTime(row["admission_date"]);
        student->Status = Convert::ToString(row["student_status"]);
        profile = student;
    }
    else if (role == "Faculty") {
        Faculty^ faculty = gcnew Faculty();
        PopulatePerson(faculty, row);
        faculty->EmployeeNumber = Convert::ToString(row["faculty_employee_number"]);
        faculty->DepartmentId = Convert::ToInt64(row["faculty_department_id"]);
        faculty->Title = Convert::ToString(row["faculty_title"]);
        faculty->HireDate = Convert::ToDateTime(row["faculty_hire_date"]);
        faculty->Status = Convert::ToString(row["faculty_status"]);
        profile = faculty;
    }
    else {
        AdminStaff^ administrator = gcnew AdminStaff();
        PopulatePerson(administrator, row);
        administrator->EmployeeNumber = Convert::ToString(row["admin_employee_number"]);
        administrator->DepartmentId = row->IsNull("admin_department_id") ? Nullable<Int64>() : Nullable<Int64>(Convert::ToInt64(row["admin_department_id"]));
        administrator->JobTitle = Convert::ToString(row["admin_job_title"]);
        administrator->HireDate = Convert::ToDateTime(row["admin_hire_date"]);
        administrator->Status = Convert::ToString(row["admin_status"]);
        profile = administrator;
    }

    return gcnew UserSession(Convert::ToInt64(row["user_id"]), Convert::ToInt64(row["person_id"]),
        Convert::ToString(row["username"]), role, Convert::ToString(row["full_name"]), profile);
}

DataTable^ AcademicService::GetAvailableSections(Int64 studentPersonId) {
    return Database::Query(
        "SELECT cs.section_id, c.course_code, c.title, c.credits, cs.section_code, "
        "CONCAT_WS(' ', fp.first_name, fp.last_name) AS faculty_name, sem.academic_year, sem.term, "
        "cs.capacity - (SELECT COUNT(*) FROM enrollments e2 WHERE e2.section_id=cs.section_id AND e2.status='Enrolled') AS seats_left "
        "FROM course_sections cs INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
        "INNER JOIN persons fp ON fp.person_id=cs.faculty_id "
        "WHERE cs.is_active=1 AND c.is_active=1 AND sem.is_active=1 AND sem.is_current=1 "
        "AND EXISTS (SELECT 1 FROM students s WHERE s.person_id=? AND s.status='Active' AND (c.programme_id IS NULL OR c.programme_id=s.programme_id)) "
        "AND NOT EXISTS (SELECT 1 FROM enrollments e WHERE e.student_id=? AND e.section_id=cs.section_id AND e.status<>'Withdrawn') "
        "AND NOT EXISTS (SELECT 1 FROM enrollments e4 INNER JOIN course_sections other_cs ON other_cs.section_id=e4.section_id "
        "WHERE e4.student_id=? AND other_cs.course_id=cs.course_id AND other_cs.semester_id=cs.semester_id AND e4.status IN ('Enrolled','Completed')) "
        "AND (SELECT COUNT(*) FROM enrollments e3 WHERE e3.section_id=cs.section_id AND e3.status='Enrolled') < cs.capacity "
        "ORDER BY c.course_code, cs.section_code",
        gcnew array<Object^>{ studentPersonId, studentPersonId, studentPersonId });
}

void AcademicService::Enroll(Int64 studentPersonId, Int64 sectionId) {
    // Lock the section row during the capacity check so two students cannot take the last seat concurrently.
    OdbcConnection^ connection = Database::OpenConnection();
    OdbcTransaction^ transaction = nullptr;
    try {
        transaction = connection->BeginTransaction(System::Data::IsolationLevel::Serializable);
        OdbcCommand^ eligibility = gcnew OdbcCommand(
            "SELECT cs.capacity FROM students s "
            "INNER JOIN course_sections cs ON cs.section_id=? "
            "INNER JOIN courses c ON c.course_id=cs.course_id "
            "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
            "WHERE s.person_id=? AND s.status='Active' AND cs.is_active=1 AND c.is_active=1 "
            "AND (c.programme_id IS NULL OR c.programme_id=s.programme_id) "
            "AND sem.is_current=1 AND sem.is_active=1 "
            "AND NOT EXISTS (SELECT 1 FROM enrollments old WHERE old.student_id=s.person_id AND old.section_id=cs.section_id AND old.status<>'Withdrawn') "
            "AND NOT EXISTS (SELECT 1 FROM enrollments old_course INNER JOIN course_sections old_cs ON old_cs.section_id=old_course.section_id "
            "WHERE old_course.student_id=s.person_id AND old_cs.course_id=cs.course_id AND old_cs.semester_id=cs.semester_id "
            "AND old_course.status IN ('Enrolled','Completed')) "
            "FOR UPDATE", connection, transaction);
        eligibility->Parameters->AddWithValue("section_id", sectionId);
        eligibility->Parameters->AddWithValue("person_id", studentPersonId);
        Object^ capacityValue = eligibility->ExecuteScalar();
        delete eligibility;
        if (capacityValue == nullptr || capacityValue == DBNull::Value)
            throw gcnew InvalidOperationException("Registration was not completed. The student or section may be inactive, outside the current semester, programme-restricted, or already selected.");

        OdbcCommand^ countCommand = gcnew OdbcCommand(
            "SELECT COUNT(*) FROM enrollments WHERE section_id=? AND status='Enrolled'", connection, transaction);
        countCommand->Parameters->AddWithValue("section_id", sectionId);
        int enrolledCount = Convert::ToInt32(countCommand->ExecuteScalar());
        delete countCommand;
        if (enrolledCount >= Convert::ToInt32(capacityValue))
            throw gcnew InvalidOperationException("This course section is full. Select another section.");

        OdbcCommand^ insert = gcnew OdbcCommand(
            "INSERT INTO enrollments (student_id, section_id, enrolled_on, status) VALUES (?, ?, CURDATE(), 'Enrolled') "
            "ON DUPLICATE KEY UPDATE status='Enrolled', enrolled_on=CURDATE()",
            connection, transaction);
        insert->Parameters->AddWithValue("student_id", studentPersonId);
        insert->Parameters->AddWithValue("section_id", sectionId);
        insert->ExecuteNonQuery();
        delete insert;
        transaction->Commit();
    }
    catch (Exception^) {
        if (transaction != nullptr) {
            try { transaction->Rollback(); } catch (Exception^) { }
        }
        throw;
    }
    finally {
        if (transaction != nullptr) delete transaction;
        delete connection;
    }
}

DataTable^ AcademicService::GetTranscript(Int64 studentPersonId) {
    return Database::Query(
        "SELECT sem.academic_year, sem.term, c.course_code, c.title, c.credits, "
        "g.letter_grade, g.numeric_score, g.grade_points, g.graded_at "
        "FROM students s INNER JOIN enrollments e ON e.student_id=s.person_id "
        "INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
        "INNER JOIN courses c ON c.course_id=cs.course_id "
        "LEFT JOIN grades g ON g.enrollment_id=e.enrollment_id "
        "WHERE s.person_id=? AND e.status<>'Withdrawn' "
        "ORDER BY sem.starts_on, c.course_code",
        gcnew array<Object^>{ studentPersonId });
}

DataTable^ AcademicService::GetStudentFees(Int64 studentPersonId) {
    return Database::Query(
        "SELECT f.fee_id, sem.academic_year, sem.term, f.description, f.amount, f.paid_amount, "
        "(f.amount-f.paid_amount) AS balance, f.due_date, f.status "
        "FROM fees f INNER JOIN semesters sem ON sem.semester_id=f.semester_id "
        "WHERE f.student_id=? ORDER BY f.due_date DESC",
        gcnew array<Object^>{ studentPersonId });
}

DataTable^ AcademicService::GetFacultySections(Int64 facultyPersonId) {
    return Database::Query(
        "SELECT cs.section_id, c.course_code, c.title, cs.section_code, sem.academic_year, sem.term, "
        "(SELECT COUNT(*) FROM enrollments e WHERE e.section_id=cs.section_id AND e.status='Enrolled') AS enrolled_count "
        "FROM course_sections cs INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
        "WHERE cs.faculty_id=? AND cs.is_active=1 ORDER BY sem.starts_on DESC, c.course_code",
        gcnew array<Object^>{ facultyPersonId });
}

DataTable^ AcademicService::GetFacultyRoster(Int64 facultyPersonId, Int64 sectionId) {
    return Database::Query(
        "SELECT e.enrollment_id, s.student_number, CONCAT_WS(' ', p.first_name, NULLIF(p.other_names,''), p.last_name) AS student_name, "
        "c.course_code, g.letter_grade, g.numeric_score "
        "FROM course_sections cs INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN enrollments e ON e.section_id=cs.section_id "
        "INNER JOIN students s ON s.person_id=e.student_id INNER JOIN persons p ON p.person_id=s.person_id "
        "LEFT JOIN grades g ON g.enrollment_id=e.enrollment_id "
        "WHERE cs.section_id=? AND cs.faculty_id=? AND e.status IN ('Enrolled','Completed') "
        "ORDER BY s.student_number",
        gcnew array<Object^>{ sectionId, facultyPersonId });
}

void AcademicService::SaveGrade(Int64 facultyPersonId, Int64 enrollmentId, String^ letterGrade, Decimal score, String^ feedback) {
    String^ letter = letterGrade == nullptr ? "" : letterGrade->Trim()->ToUpperInvariant();
    Dictionary<String^, Decimal>^ points = gcnew Dictionary<String^, Decimal>();
    points["A"] = Decimal(4.0); points["A-"] = Decimal(3.7); points["B+"] = Decimal(3.3); points["B"] = Decimal(3.0);
    points["B-"] = Decimal(2.7); points["C+"] = Decimal(2.3); points["C"] = Decimal(2.0); points["C-"] = Decimal(1.7);
    points["D+"] = Decimal(1.3); points["D"] = Decimal(1.0); points["F"] = Decimal(0.0);
    if (!points->ContainsKey(letter))
        throw gcnew ArgumentException("Use one of these grade letters: A, A-, B+, B, B-, C+, C, C-, D+, D or F.");
    if (score < 0 || score > 100) throw gcnew ArgumentOutOfRangeException("score", "Score must be between 0 and 100.");

    int changed = Database::Execute(
        "INSERT INTO grades (enrollment_id, letter_grade, numeric_score, grade_points, feedback, graded_by, graded_at) "
        "SELECT ?, ?, ?, ?, ?, ?, NOW() WHERE EXISTS ("
        "SELECT 1 FROM enrollments e INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        "WHERE e.enrollment_id=? AND cs.faculty_id=? AND e.status IN ('Enrolled','Completed')) "
        "ON DUPLICATE KEY UPDATE letter_grade=VALUES(letter_grade), numeric_score=VALUES(numeric_score), "
        "grade_points=VALUES(grade_points), feedback=VALUES(feedback), graded_by=VALUES(graded_by), graded_at=NOW()",
        gcnew array<Object^>{ enrollmentId, letter, score, points[letter], feedback, facultyPersonId, enrollmentId, facultyPersonId });
    if (changed < 1)
        throw gcnew InvalidOperationException("Grade not saved. Confirm that the selected student belongs to one of your assigned sections.");
}

DataTable^ AcademicService::GetCurrentRegistrations(Int64 studentPersonId) {
    return Database::Query(
        "SELECT e.enrollment_id, c.course_code, c.title, c.credits, cs.section_code, sem.academic_year, sem.term, e.enrolled_on, "
        "CASE WHEN g.grade_id IS NULL THEN 'Not graded' ELSE g.letter_grade END AS grade "
        "FROM enrollments e INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        "INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
        "LEFT JOIN grades g ON g.enrollment_id=e.enrollment_id "
        "WHERE e.student_id=? AND e.status='Enrolled' ORDER BY sem.starts_on DESC, c.course_code",
        gcnew array<Object^>{ studentPersonId });
}

void AcademicService::Withdraw(Int64 studentPersonId, Int64 enrollmentId) {
    // Only the owning student may drop, only while enrolled, and never after a grade has been recorded.
    int changed = Database::Execute(
        "UPDATE enrollments SET status='Withdrawn' WHERE enrollment_id=? AND student_id=? AND status='Enrolled' "
        "AND NOT EXISTS (SELECT 1 FROM grades g WHERE g.enrollment_id=enrollments.enrollment_id)",
        gcnew array<Object^>{ enrollmentId, studentPersonId });
    if (changed < 1)
        throw gcnew InvalidOperationException("This registration cannot be dropped. It may already be graded, completed or withdrawn.");
}

DataTable^ AcademicService::GetStudentSummary(Int64 studentPersonId) {
    return Database::Query(
        "SELECT "
        "(SELECT ROUND(SUM(c.credits*g.grade_points)/NULLIF(SUM(c.credits),0),2) FROM enrollments e "
        " INNER JOIN course_sections cs ON cs.section_id=e.section_id INNER JOIN courses c ON c.course_id=cs.course_id "
        " INNER JOIN grades g ON g.enrollment_id=e.enrollment_id WHERE e.student_id=? AND e.status<>'Withdrawn') AS cgpa, "
        "(SELECT COALESCE(SUM(CASE WHEN g.grade_points>0 THEN c.credits ELSE 0 END),0) FROM enrollments e "
        " INNER JOIN course_sections cs ON cs.section_id=e.section_id INNER JOIN courses c ON c.course_id=cs.course_id "
        " INNER JOIN grades g ON g.enrollment_id=e.enrollment_id WHERE e.student_id=? AND e.status<>'Withdrawn') AS earned_credits, "
        "(SELECT pr.required_credits FROM students s INNER JOIN programmes pr ON pr.programme_id=s.programme_id WHERE s.person_id=?) AS required_credits, "
        "(SELECT COUNT(*) FROM enrollments WHERE student_id=? AND status='Enrolled') AS current_courses, "
        "(SELECT COALESCE(SUM(amount-paid_amount),0) FROM fees WHERE student_id=? AND status<>'Cancelled') AS fee_balance",
        gcnew array<Object^>{ studentPersonId, studentPersonId, studentPersonId, studentPersonId, studentPersonId });
}

DataTable^ AcademicService::GetFacultySummary(Int64 facultyPersonId) {
    return Database::Query(
        "SELECT "
        "(SELECT COUNT(*) FROM course_sections WHERE faculty_id=? AND is_active=1) AS sections, "
        "(SELECT COUNT(*) FROM enrollments e INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        " WHERE cs.faculty_id=? AND e.status IN ('Enrolled','Completed')) AS students, "
        "(SELECT COUNT(*) FROM enrollments e INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        " LEFT JOIN grades g ON g.enrollment_id=e.enrollment_id "
        " WHERE cs.faculty_id=? AND e.status='Enrolled' AND g.grade_id IS NULL) AS pending_grades",
        gcnew array<Object^>{ facultyPersonId, facultyPersonId, facultyPersonId });
}

DataTable^ ReportService::GetGraduationList() {
    return Database::Query(
        "SELECT x.student_number, x.student_name, x.programme, x.cgpa, x.earned_credits, x.required_credits, "
        "(SELECT gc.class_name FROM graduation_classifications gc WHERE x.cgpa >= gc.min_cgpa ORDER BY gc.min_cgpa DESC LIMIT 1) AS graduating_class "
        "FROM (SELECT s.student_number, CONCAT_WS(' ', p.first_name, NULLIF(p.other_names,''), p.last_name) AS student_name, "
        "pr.name AS programme, pr.required_credits, "
        "ROUND(SUM(c.credits * g.grade_points) / NULLIF(SUM(c.credits),0), 2) AS cgpa, "
        "SUM(CASE WHEN g.grade_points > 0 THEN c.credits ELSE 0 END) AS earned_credits "
        "FROM students s INNER JOIN persons p ON p.person_id=s.person_id "
        "INNER JOIN programmes pr ON pr.programme_id=s.programme_id "
        "INNER JOIN enrollments e ON e.student_id=s.person_id AND e.status<>'Withdrawn' "
        "INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        "INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN grades g ON g.enrollment_id=e.enrollment_id "
        "WHERE s.status IN ('Active','Graduated') GROUP BY s.person_id, s.student_number, p.first_name, p.other_names, p.last_name, pr.name, pr.required_credits) x "
        "WHERE x.earned_credits >= x.required_credits "
        "AND EXISTS (SELECT 1 FROM graduation_classifications gc WHERE x.cgpa >= gc.min_cgpa) "
        "ORDER BY x.cgpa DESC, x.student_name",
        nullptr);
}

DataTable^ ReportService::GetTranscriptByStudentNumber(String^ studentNumber) {
    return Database::Query(
        "SELECT sem.academic_year, sem.term, s.student_number, "
        "CONCAT_WS(' ', p.first_name, NULLIF(p.other_names,''), p.last_name) AS student_name, "
        "pr.name AS programme, c.course_code, c.title, c.credits, g.letter_grade, g.numeric_score, g.grade_points "
        "FROM students s INNER JOIN persons p ON p.person_id=s.person_id "
        "INNER JOIN programmes pr ON pr.programme_id=s.programme_id "
        "INNER JOIN enrollments e ON e.student_id=s.person_id AND e.status<>'Withdrawn' "
        "INNER JOIN course_sections cs ON cs.section_id=e.section_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id "
        "INNER JOIN courses c ON c.course_id=cs.course_id "
        "LEFT JOIN grades g ON g.enrollment_id=e.enrollment_id "
        "WHERE s.student_number=? ORDER BY sem.starts_on, c.course_code",
        gcnew array<Object^>{ studentNumber->Trim() });
}

DataTable^ ReportService::GetOutstandingFees() {
    return Database::Query(
        "SELECT s.student_number, CONCAT_WS(' ', p.first_name, NULLIF(p.other_names,''), p.last_name) AS student_name, "
        "sem.academic_year, sem.term, f.description, f.amount, f.paid_amount, (f.amount-f.paid_amount) AS balance, f.due_date, f.status "
        "FROM fees f INNER JOIN students s ON s.person_id=f.student_id INNER JOIN persons p ON p.person_id=s.person_id "
        "INNER JOIN semesters sem ON sem.semester_id=f.semester_id "
        "WHERE f.status IN ('Pending','Partially Paid') ORDER BY f.due_date, s.student_number LIMIT 5000",
        nullptr);
}

DataTable^ ReportService::GetSectionEnrollmentSummary() {
    return Database::Query(
        "SELECT sem.academic_year, sem.term, c.course_code, c.title, cs.section_code, "
        "CONCAT_WS(' ', fp.first_name, fp.last_name) AS lecturer, cs.capacity, "
        "(SELECT COUNT(*) FROM enrollments e WHERE e.section_id=cs.section_id AND e.status='Enrolled') AS enrolled, "
        "(SELECT COUNT(*) FROM enrollments e2 INNER JOIN grades g2 ON g2.enrollment_id=e2.enrollment_id WHERE e2.section_id=cs.section_id) AS graded "
        "FROM course_sections cs INNER JOIN courses c ON c.course_id=cs.course_id "
        "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id INNER JOIN persons fp ON fp.person_id=cs.faculty_id "
        "WHERE cs.is_active=1 ORDER BY sem.starts_on DESC, c.course_code, cs.section_code LIMIT 5000",
        nullptr);
}

DataTable^ ReportService::GetAuditLog() {
    return Database::Query(
        "SELECT a.created_at, COALESCE(u.username, '(none)') AS username, a.action, a.entity_name, a.entity_key, a.details "
        "FROM audit_logs a LEFT JOIN users u ON u.user_id=a.user_id ORDER BY a.audit_id DESC LIMIT 300",
        nullptr);
}

void AuditService::Log(Int64 userId, String^ action, String^ entityName, String^ entityKey, String^ details) {
    try {
        Object^ user = nullptr;
        if (userId > 0) user = userId;
        String^ shortDetails = details;
        if (shortDetails != nullptr && shortDetails->Length > 900) shortDetails = shortDetails->Substring(0, 900);
        Database::Execute(
            "INSERT INTO audit_logs (user_id, action, entity_name, entity_key, details) VALUES (?, ?, ?, ?, ?)",
            gcnew array<Object^>{ user, action, entityName, entityKey, shortDetails });
    }
    catch (Exception^) {
        // Auditing must never block a legitimate operation or the login screen.
    }
}

static array<EntitySpec^>^ BuildSpecs() {
    return gcnew array<EntitySpec^>{
        gcnew EntitySpec("Persons", "persons", "person_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("first_name", "First name", "Required. Admission/staff form field.", false),
            gcnew FieldSpec("last_name", "Last name", "Required. Admission/staff form field.", false),
            gcnew FieldSpec("other_names", "Other names", "Optional", true),
            gcnew FieldSpec("email", "Email", "Optional; must be unique when supplied.", true),
            gcnew FieldSpec("phone", "Phone", "Optional", true),
            gcnew FieldSpec("gender", "Gender", "Optional; use the institution's approved values.", true),
            gcnew FieldSpec("date_of_birth", "Date of birth", "Optional; YYYY-MM-DD.", true),
            gcnew FieldSpec("address", "Address", "Optional", true)
        }, "SELECT person_id, first_name, last_name, other_names, email, phone, gender, date_of_birth, address FROM persons ORDER BY person_id DESC",
        "DELETE FROM persons WHERE person_id=?"),

        gcnew EntitySpec("Departments", "departments", "department_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("code", "Code", "Required; unique short code.", false),
            gcnew FieldSpec("name", "Name", "Required", false),
            gcnew FieldSpec("description", "Description", "Optional", true),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0.", false)
        }, "SELECT department_id, code, name, description, is_active FROM departments ORDER BY department_id DESC",
        "UPDATE departments SET is_active=0 WHERE department_id=?"),

        gcnew EntitySpec("Programmes", "programmes", "programme_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("department_id", "Department ID", "Existing department_id.", false),
            gcnew FieldSpec("code", "Code", "Required; unique.", false),
            gcnew FieldSpec("name", "Name", "Required", false),
            gcnew FieldSpec("duration_years", "Duration in years", "Whole number.", false),
            gcnew FieldSpec("required_credits", "Required credits", "Approved graduation credit requirement.", false),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0.", false)
        }, "SELECT programme_id, department_id, code, name, duration_years, required_credits, is_active FROM programmes ORDER BY programme_id DESC",
        "UPDATE programmes SET is_active=0 WHERE programme_id=?"),

        gcnew EntitySpec("Students", "students", "person_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("person_id", "Person ID", "Existing persons.person_id. Create the Person record first.", false),
            gcnew FieldSpec("student_number", "Student number", "Required; unique.", false),
            gcnew FieldSpec("programme_id", "Programme ID", "Existing programme_id.", false),
            gcnew FieldSpec("admission_date", "Admission date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("entry_year", "Entry year", "Four-digit year.", false),
            gcnew FieldSpec("status", "Status", "Active, Inactive, Suspended or Graduated.", false)
        }, "SELECT person_id, student_number, programme_id, admission_date, entry_year, status FROM students ORDER BY person_id DESC",
        "UPDATE students SET status='Inactive' WHERE person_id=?"),

        gcnew EntitySpec("Faculty", "faculty", "person_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("person_id", "Person ID", "Existing persons.person_id. Create the Person record first.", false),
            gcnew FieldSpec("employee_number", "Employee number", "Required; unique.", false),
            gcnew FieldSpec("department_id", "Department ID", "Existing department_id.", false),
            gcnew FieldSpec("title", "Title", "Required", false),
            gcnew FieldSpec("hire_date", "Hire date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("status", "Status", "Active or Inactive.", false)
        }, "SELECT person_id, employee_number, department_id, title, hire_date, status FROM faculty ORDER BY person_id DESC",
        "UPDATE faculty SET status='Inactive' WHERE person_id=?"),

        gcnew EntitySpec("Admin Staff", "admin_staff", "person_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("person_id", "Person ID", "Existing persons.person_id. Create the Person record first.", false),
            gcnew FieldSpec("employee_number", "Employee number", "Required; unique.", false),
            gcnew FieldSpec("department_id", "Department ID", "Existing department_id, or blank.", true),
            gcnew FieldSpec("job_title", "Job title", "Required", false),
            gcnew FieldSpec("hire_date", "Hire date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("status", "Status", "Active or Inactive.", false)
        }, "SELECT person_id, employee_number, department_id, job_title, hire_date, status FROM admin_staff ORDER BY person_id DESC",
        "UPDATE admin_staff SET status='Inactive' WHERE person_id=?"),

        gcnew EntitySpec("Users", "users", "user_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("person_id", "Person ID", "Existing person_id; each person has one login.", false),
            gcnew FieldSpec("username", "Username", "Required; unique.", false),
            gcnew FieldSpec("role", "Role", "Admin, Faculty or Student.", false),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0. Password changes use Create Login.", false)
        }, "SELECT user_id, person_id, username, role, is_active, created_at FROM users ORDER BY user_id DESC",
        "UPDATE users SET is_active=0 WHERE user_id=?"),

        gcnew EntitySpec("Semesters", "semesters", "semester_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("academic_year", "Academic year", "Example: 2026/2027.", false),
            gcnew FieldSpec("term", "Term", "Example: Semester 1.", false),
            gcnew FieldSpec("starts_on", "Start date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("ends_on", "End date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("is_current", "Current (1/0)", "Use 1 or 0; only one should be current.", false),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0.", false)
        }, "SELECT semester_id, academic_year, term, starts_on, ends_on, is_current, is_active FROM semesters ORDER BY semester_id DESC",
        "UPDATE semesters SET is_active=0, is_current=0 WHERE semester_id=?"),

        gcnew EntitySpec("Courses", "courses", "course_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("department_id", "Department ID", "Existing department_id.", false),
            gcnew FieldSpec("programme_id", "Programme ID", "Existing programme_id, or blank.", true),
            gcnew FieldSpec("course_code", "Course code", "Required; unique.", false),
            gcnew FieldSpec("title", "Title", "Required", false),
            gcnew FieldSpec("credits", "Credits", "Positive whole number.", false),
            gcnew FieldSpec("level", "Level", "Example: 100, 200, 300 or 400.", false),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0.", false)
        }, "SELECT course_id, department_id, programme_id, course_code, title, credits, level, is_active FROM courses ORDER BY course_id DESC",
        "UPDATE courses SET is_active=0 WHERE course_id=?"),

        gcnew EntitySpec("Course Sections", "course_sections", "section_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("course_id", "Course ID", "Existing course_id.", false),
            gcnew FieldSpec("semester_id", "Semester ID", "Existing semester_id.", false),
            gcnew FieldSpec("faculty_id", "Faculty person ID", "Existing faculty.person_id.", false),
            gcnew FieldSpec("section_code", "Section code", "Example: A.", false),
            gcnew FieldSpec("capacity", "Capacity", "Positive whole number.", false),
            gcnew FieldSpec("is_active", "Active (1/0)", "Use 1 or 0.", false)
        }, "SELECT section_id, course_id, semester_id, faculty_id, section_code, capacity, is_active FROM course_sections ORDER BY section_id DESC",
        "UPDATE course_sections SET is_active=0 WHERE section_id=?"),

        gcnew EntitySpec("Enrollments", "enrollments", "enrollment_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("student_id", "Student person ID", "Existing students.person_id.", false),
            gcnew FieldSpec("section_id", "Section ID", "Existing section_id.", false),
            gcnew FieldSpec("enrolled_on", "Enrolled on", "YYYY-MM-DD.", false),
            gcnew FieldSpec("status", "Status", "Enrolled, Completed or Withdrawn.", false)
        }, "SELECT enrollment_id, student_id, section_id, enrolled_on, status FROM enrollments ORDER BY enrollment_id DESC",
        "UPDATE enrollments SET status='Withdrawn' WHERE enrollment_id=?"),

        gcnew EntitySpec("Fees", "fees", "fee_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("student_id", "Student person ID", "Existing students.person_id.", false),
            gcnew FieldSpec("semester_id", "Semester ID", "Existing semester_id.", false),
            gcnew FieldSpec("description", "Description", "Required", false),
            gcnew FieldSpec("amount", "Amount", "Numeric amount.", false),
            gcnew FieldSpec("due_date", "Due date", "YYYY-MM-DD.", false),
            gcnew FieldSpec("paid_amount", "Paid amount", "Numeric amount from 0 to amount.", false),
            gcnew FieldSpec("status", "Status", "Pending, Partially Paid, Paid or Cancelled.", false)
        }, "SELECT fee_id, student_id, semester_id, description, amount, due_date, paid_amount, status FROM fees ORDER BY fee_id DESC",
        "UPDATE fees SET status='Cancelled' WHERE fee_id=?"),

        gcnew EntitySpec("Grades", "grades", "grade_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("enrollment_id", "Enrollment ID", "Existing enrollment_id. One grade row per enrollment.", false),
            gcnew FieldSpec("letter_grade", "Letter grade", "Example: A-, B+ or C.", false),
            gcnew FieldSpec("numeric_score", "Numeric score", "Number from 0 to 100.", false),
            gcnew FieldSpec("grade_points", "Grade points", "Number from 0.00 to 4.00.", false),
            gcnew FieldSpec("feedback", "Feedback", "Optional", true),
            gcnew FieldSpec("graded_by", "Faculty person ID", "Existing faculty.person_id, or blank.", true)
        }, "SELECT grade_id, enrollment_id, letter_grade, numeric_score, grade_points, feedback, graded_by, graded_at FROM grades ORDER BY grade_id DESC",
        "DELETE FROM grades WHERE grade_id=?"),

        gcnew EntitySpec("Graduation Classes", "graduation_classifications", "class_id", gcnew array<FieldSpec^>{
            gcnew FieldSpec("class_name", "Class name", "Example: First Class.", false),
            gcnew FieldSpec("min_cgpa", "Minimum CGPA", "Number from 0.00 to 4.00.", false),
            gcnew FieldSpec("sort_order", "Sort order", "Whole number; higher CGPA bands have higher order.", false)
        }, "SELECT class_id, class_name, min_cgpa, sort_order FROM graduation_classifications ORDER BY min_cgpa DESC",
        "DELETE FROM graduation_classifications WHERE class_id=?")
    };
}


// ---- Record Editor hints: lookups, choices, dates, flags and numbers -----------------------------------------
static String^ LookupDepartments() { return "SELECT department_id AS id, CONCAT(code, ' - ', name) AS label FROM departments ORDER BY code"; }
static String^ LookupProgrammes() { return "SELECT programme_id AS id, CONCAT(code, ' - ', name) AS label FROM programmes ORDER BY code"; }
static String^ LookupSemesters() { return "SELECT semester_id AS id, CONCAT(academic_year, ' ', term) AS label FROM semesters ORDER BY starts_on DESC"; }
static String^ LookupCourses() { return "SELECT course_id AS id, CONCAT(course_code, ' - ', title) AS label FROM courses ORDER BY course_code"; }
static String^ LookupFaculty() {
    return "SELECT f.person_id AS id, CONCAT(f.employee_number, ' - ', p.first_name, ' ', p.last_name) AS label "
           "FROM faculty f INNER JOIN persons p ON p.person_id=f.person_id WHERE f.status='Active' ORDER BY f.employee_number";
}
static String^ LookupStudents() {
    return "SELECT s.person_id AS id, CONCAT(s.student_number, ' - ', p.first_name, ' ', p.last_name) AS label "
           "FROM students s INNER JOIN persons p ON p.person_id=s.person_id ORDER BY s.student_number LIMIT 5000";
}
static String^ LookupSections() {
    return "SELECT cs.section_id AS id, CONCAT(c.course_code, '-', cs.section_code, ' (', sem.academic_year, ' ', sem.term, ')') AS label "
           "FROM course_sections cs INNER JOIN courses c ON c.course_id=cs.course_id "
           "INNER JOIN semesters sem ON sem.semester_id=cs.semester_id ORDER BY sem.starts_on DESC, c.course_code LIMIT 5000";
}
static String^ LookupEnrollments() {
    return "SELECT e.enrollment_id AS id, CONCAT(s.student_number, ' | ', c.course_code, '-', cs.section_code) AS label "
           "FROM enrollments e INNER JOIN students s ON s.person_id=e.student_id "
           "INNER JOIN course_sections cs ON cs.section_id=e.section_id INNER JOIN courses c ON c.course_id=cs.course_id "
           "ORDER BY e.enrollment_id DESC LIMIT 5000";
}
static String^ LookupPersonsWithoutRole(String^ roleTable) {
    return "SELECT p.person_id AS id, CONCAT(CAST(p.person_id AS CHAR), ' - ', p.first_name, ' ', p.last_name) AS label "
           "FROM persons p WHERE p.person_id NOT IN (SELECT person_id FROM " + roleTable + ") ORDER BY p.person_id DESC LIMIT 5000";
}
static String^ LookupAllPersons() {
    return "SELECT p.person_id AS id, CONCAT(CAST(p.person_id AS CHAR), ' - ', p.first_name, ' ', p.last_name) AS label "
           "FROM persons p ORDER BY p.person_id DESC LIMIT 5000";
}

static void ApplyEditorHints(EntitySpec^ spec) {
    for each (FieldSpec ^ f in spec->Fields) {
        String^ n = f->Name;
        String^ t = spec->TableName;
        if (n == "is_active" || n == "is_current") { f->Kind = "bool"; }
        else if (n == "date_of_birth" || n == "admission_date" || n == "hire_date" || n == "starts_on" ||
                 n == "ends_on" || n == "enrolled_on" || n == "due_date") { f->Kind = "date"; }
        else if (n == "gender") { f->Kind = "choice"; f->Options = "Male|Female|Other|Prefer not to say"; }
        else if (n == "role") { f->Kind = "choice"; f->Options = "Admin|Faculty|Student"; }
        else if (n == "letter_grade") { f->Kind = "choice"; f->Options = "A|A-|B+|B|B-|C+|C|C-|D+|D|F"; }
        else if (n == "status") {
            f->Kind = "choice";
            if (t == "students") f->Options = "Active|Inactive|Suspended|Graduated";
            else if (t == "enrollments") f->Options = "Enrolled|Completed|Withdrawn";
            else if (t == "fees") f->Options = "Pending|Partially Paid|Paid|Cancelled";
            else f->Options = "Active|Inactive";
        }
        else if (n == "credits" || n == "level" || n == "duration_years" || n == "required_credits" ||
                 n == "capacity" || n == "entry_year" || n == "sort_order") { f->Kind = "int"; }
        else if (n == "amount" || n == "paid_amount" || n == "numeric_score" || n == "grade_points" || n == "min_cgpa") { f->Kind = "decimal"; }
        else if (n == "department_id") { f->Kind = "lookup"; f->LookupSql = LookupDepartments(); }
        else if (n == "programme_id") { f->Kind = "lookup"; f->LookupSql = LookupProgrammes(); }
        else if (n == "semester_id") { f->Kind = "lookup"; f->LookupSql = LookupSemesters(); }
        else if (n == "course_id") { f->Kind = "lookup"; f->LookupSql = LookupCourses(); }
        else if (n == "faculty_id" || n == "graded_by") { f->Kind = "lookup"; f->LookupSql = LookupFaculty(); }
        else if (n == "student_id") { f->Kind = "lookup"; f->LookupSql = LookupStudents(); }
        else if (n == "section_id") { f->Kind = "lookup"; f->LookupSql = LookupSections(); }
        else if (n == "enrollment_id") { f->Kind = "lookup"; f->LookupSql = LookupEnrollments(); }
        else if (n == "person_id") {
            f->Kind = "lookup";
            if (t == "students" || t == "faculty" || t == "admin_staff") f->LookupSql = LookupPersonsWithoutRole(t);
            else f->LookupSql = LookupAllPersons();
        }
    }
}

array<EntitySpec^>^ AdminCrudService::GetSpecs() {
    array<EntitySpec^>^ specs = BuildSpecs();
    for each (EntitySpec ^ spec in specs) ApplyEditorHints(spec);
    return specs;
}

DataTable^ AdminCrudService::LoadLookup(String^ lookupSql) {
    return Database::Query(lookupSql, nullptr);
}

// Builds the optional WHERE clause used by server-side search.
static String^ SearchWhere(EntitySpec^ spec, String^ search) {
    if (String::IsNullOrWhiteSpace(search)) return "";
    List<String^>^ columns = gcnew List<String^>();
    columns->Add("CAST(" + spec->PrimaryKey + " AS CHAR)");
    for each (FieldSpec ^ f in spec->Fields)
        if (!String::Equals(f->Name, spec->PrimaryKey, StringComparison::OrdinalIgnoreCase))
            columns->Add("CAST(" + f->Name + " AS CHAR)");
    return " WHERE CONCAT_WS(' ', " + String::Join(", ", columns->ToArray()) + ") LIKE ?";
}

static String^ SearchPattern(String^ search) {
    String^ term = search->Trim()->Replace("\\", "\\\\")->Replace("%", "\\%")->Replace("_", "\\_");
    return "%" + term + "%";
}

DataTable^ AdminCrudService::Load(String^ key, String^ search) {
    EntitySpec^ spec = GetSpec(key);
    String^ sql = spec->SelectSql;
    String^ orderBy = "";
    int split = sql->LastIndexOf(" ORDER BY ", StringComparison::Ordinal);
    if (split > 0) { orderBy = sql->Substring(split); sql = sql->Substring(0, split); }
    String^ where = SearchWhere(spec, search);
    String^ full = sql + where + orderBy + " LIMIT " + Convert::ToString(MaxRows);
    if (where->Length == 0) return Database::Query(full, nullptr);
    return Database::Query(full, gcnew array<Object^>{ SearchPattern(search) });
}

Int64 AdminCrudService::Count(String^ key, String^ search) {
    EntitySpec^ spec = GetSpec(key);
    String^ where = SearchWhere(spec, search);
    Object^ result;
    if (where->Length == 0) result = Database::Scalar("SELECT COUNT(*) FROM " + spec->TableName, nullptr);
    else result = Database::Scalar("SELECT COUNT(*) FROM " + spec->TableName + where, gcnew array<Object^>{ SearchPattern(search) });
    return Convert::ToInt64(result);
}

EntitySpec^ AdminCrudService::GetSpec(String^ key) {
    for each (EntitySpec ^ spec in GetSpecs())
        if (String::Equals(spec->Key, key, StringComparison::OrdinalIgnoreCase)) return spec;
    throw gcnew ArgumentException("Unknown administration section: " + key);
}

DataTable^ AdminCrudService::Load(String^ key) {
    return Load(key, nullptr);
}

void AdminCrudService::Save(String^ key, array<Object^>^ values, Nullable<Int64> primaryKey) {
    EntitySpec^ spec = GetSpec(key);
    if (values == nullptr || values->Length != spec->Fields->Length)
        throw gcnew ArgumentException("The form values do not match the selected record type.");
    if (String::Equals(spec->Key, "Users", StringComparison::OrdinalIgnoreCase)) {
        if (!primaryKey.HasValue)
            throw gcnew InvalidOperationException("Create user accounts through the Create login workflow so passwords are securely hashed.");
        String^ requestedRole = Convert::ToString(values[2]);
        if (requestedRole != "Admin" && requestedRole != "Faculty" && requestedRole != "Student")
            throw gcnew ArgumentException("Role must be Admin, Faculty or Student.");
        Int64 requestedPersonId = Convert::ToInt64(values[0]);
        String^ roleTable = requestedRole == "Student" ? "students" : (requestedRole == "Faculty" ? "faculty" : "admin_staff");
        Object^ roleCount = Database::Scalar("SELECT COUNT(*) FROM " + roleTable + " WHERE person_id=? AND status='Active'",
            gcnew array<Object^>{ requestedPersonId });
        if (roleCount == nullptr || Convert::ToInt32(roleCount) == 0)
            throw gcnew InvalidOperationException("The selected Person ID does not have an Active " + requestedRole + " record.");
    }
    String^ sql;
    array<Object^>^ parameters;
    if (primaryKey.HasValue) {
        List<String^>^ assignments = gcnew List<String^>();
        List<Object^>^ updateValues = gcnew List<Object^>();
        for (int i=0; i<spec->Fields->Length; ++i) {
            if (String::Equals(spec->Fields[i]->Name, spec->PrimaryKey, StringComparison::OrdinalIgnoreCase)) continue;
            assignments->Add(spec->Fields[i]->Name + "=?");
            updateValues->Add(values[i]);
        }
        if (assignments->Count == 0) return;
        updateValues->Add(primaryKey.Value);
        parameters = updateValues->ToArray();
        sql = "UPDATE " + spec->TableName + " SET " + String::Join(", ", assignments->ToArray()) + " WHERE " + spec->PrimaryKey + "=?";
    }
    else {
        array<String^>^ names = gcnew array<String^>(spec->Fields->Length);
        array<String^>^ marks = gcnew array<String^>(spec->Fields->Length);
        parameters = values;
        for (int i=0; i<spec->Fields->Length; ++i) {
            names[i] = spec->Fields[i]->Name;
            marks[i] = "?";
        }
        sql = "INSERT INTO " + spec->TableName + " (" + String::Join(", ", names) + ") VALUES (" + String::Join(", ", marks) + ")";
    }
    Database::Execute(sql, parameters);
}

void AdminCrudService::Deactivate(String^ key, Int64 primaryKey) {
    // A Person is referenced by role records, login accounts and academic history.
    // Never physically delete it. Deactivate all role records and its login in one transaction.
    if (String::Equals(key, "Persons", StringComparison::OrdinalIgnoreCase)) {
        OdbcConnection^ connection = Database::OpenConnection();
        OdbcTransaction^ transaction = nullptr;
        try {
            transaction = connection->BeginTransaction(System::Data::IsolationLevel::ReadCommitted);
            array<String^>^ statements = gcnew array<String^>{
                "UPDATE students SET status='Inactive' WHERE person_id=?",
                "UPDATE faculty SET status='Inactive' WHERE person_id=?",
                "UPDATE admin_staff SET status='Inactive' WHERE person_id=?",
                "UPDATE users SET is_active=0 WHERE person_id=?"
            };
            for each (String ^ statement in statements) {
                OdbcCommand^ command = gcnew OdbcCommand(statement, connection, transaction);
                command->Parameters->AddWithValue("person_id", primaryKey);
                command->ExecuteNonQuery();
                delete command;
            }
            transaction->Commit();
        }
        catch (Exception^) {
            if (transaction != nullptr) {
                try { transaction->Rollback(); } catch (Exception^) { }
            }
            throw;
        }
        finally {
            if (transaction != nullptr) delete transaction;
            delete connection;
        }
        return;
    }

    EntitySpec^ spec = GetSpec(key);
    Database::Execute(spec->DeactivateSql, gcnew array<Object^>{ primaryKey });
}

void AdminCrudService::CreateLogin(Int64 personId, String^ username, String^ role, String^ password) {
    if (String::IsNullOrWhiteSpace(username) || String::IsNullOrWhiteSpace(password))
        throw gcnew ArgumentException("Username and password are required.");
    if (password->Length < 10) throw gcnew ArgumentException("Use a password with at least 10 characters.");
    if (role != "Admin" && role != "Faculty" && role != "Student")
        throw gcnew ArgumentException("Role must be Admin, Faculty or Student.");
    String^ roleTable = role == "Student" ? "students" : (role == "Faculty" ? "faculty" : "admin_staff");
    Object^ roleRecord = Database::Scalar("SELECT COUNT(*) FROM " + roleTable + " WHERE person_id=? AND status='Active'",
        gcnew array<Object^>{ personId });
    if (roleRecord == nullptr || Convert::ToInt32(roleRecord) == 0)
        throw gcnew InvalidOperationException("The selected Person ID does not have an Active " + role + " record. Create or activate the role record first.");
    String^ salt = PasswordSecurity::CreateSalt();
    String^ hash = PasswordSecurity::HashPassword(password, salt);
    Database::Execute(
        "INSERT INTO users (person_id, username, password_salt, password_hash, role, is_active) VALUES (?, ?, ?, ?, ?, 1)",
        gcnew array<Object^>{ personId, username->Trim(), salt, hash, role });
}
