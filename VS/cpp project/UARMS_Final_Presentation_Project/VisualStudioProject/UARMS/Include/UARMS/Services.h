#pragma once
#include "Models.h"
using namespace System;
using namespace System::Data;

namespace UARMS {
    public ref class AuthService abstract sealed {
    public:
        static UserSession^ Login(String^ username, String^ password);
    };

    public ref class AcademicService abstract sealed {
    public:
        static DataTable^ GetAvailableSections(Int64 studentPersonId);
        static void Enroll(Int64 studentPersonId, Int64 sectionId);
        static DataTable^ GetTranscript(Int64 studentPersonId);
        static DataTable^ GetStudentFees(Int64 studentPersonId);
        static DataTable^ GetFacultySections(Int64 facultyPersonId);
        static DataTable^ GetFacultyRoster(Int64 facultyPersonId, Int64 sectionId);
        static void SaveGrade(Int64 facultyPersonId, Int64 enrollmentId, String^ letterGrade, Decimal score, String^ feedback);
        // Student self-service: current registrations and dropping an ungraded course.
        static DataTable^ GetCurrentRegistrations(Int64 studentPersonId);
        static void Withdraw(Int64 studentPersonId, Int64 enrollmentId);
        // One-row summaries shown on the Student and Faculty dashboards.
        static DataTable^ GetStudentSummary(Int64 studentPersonId);
        static DataTable^ GetFacultySummary(Int64 facultyPersonId);
    };

    public ref class ReportService abstract sealed {
    public:
        static DataTable^ GetGraduationList();
        static DataTable^ GetTranscriptByStudentNumber(String^ studentNumber);
        static DataTable^ GetOutstandingFees();
        static DataTable^ GetSectionEnrollmentSummary();
        static DataTable^ GetAuditLog();
    };

    // Writes security-relevant events to the audit_logs table. Failures never interrupt the user.
    public ref class AuditService abstract sealed {
    public:
        static void Log(Int64 userId, String^ action, String^ entityName, String^ entityKey, String^ details);
    };

    public ref class FieldSpec sealed {
    public:
        property String^ Name;
        property String^ Label;
        property String^ Hint;
        property bool Nullable;
        // Kind controls which input the Record Editor shows: text, int, decimal, date, bool, choice or lookup.
        property String^ Kind;
        // For Kind == "lookup": SQL returning two columns named id and label.
        property String^ LookupSql;
        // For Kind == "choice": pipe-separated list of allowed values.
        property String^ Options;
        FieldSpec(String^ name, String^ label, String^ hint, bool nullable) {
            Name=name; Label=label; Hint=hint; Nullable=nullable; Kind="text"; LookupSql=nullptr; Options=nullptr;
        }
    };

    public ref class EntitySpec sealed {
    public:
        property String^ Key;
        property String^ TableName;
        property String^ PrimaryKey;
        property array<FieldSpec^>^ Fields;
        property String^ SelectSql;
        property String^ DeactivateSql;
        EntitySpec(String^ key, String^ tableName, String^ primaryKey,
                   array<FieldSpec^>^ fields, String^ selectSql, String^ deactivateSql) {
            Key=key; TableName=tableName; PrimaryKey=primaryKey;
            Fields=fields; SelectSql=selectSql; DeactivateSql=deactivateSql;
        }
    };

    public ref class AdminCrudService abstract sealed {
    public:
        static array<EntitySpec^>^ GetSpecs();
        static EntitySpec^ GetSpec(String^ key);
        static DataTable^ Load(String^ key);
        // Server-side search (LIKE across the entity's columns) limited to MaxRows so 10,000+ records stay responsive.
        static DataTable^ Load(String^ key, String^ search);
        static Int64 Count(String^ key, String^ search);
        static DataTable^ LoadLookup(String^ lookupSql);
        literal int MaxRows = 1000;
        static void Save(String^ key, array<Object^>^ values, Nullable<Int64> primaryKey);
        static void Deactivate(String^ key, Int64 primaryKey);
        static void CreateLogin(Int64 personId, String^ username, String^ role, String^ password);
    };
}
