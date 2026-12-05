#pragma once
using namespace System;

namespace UARMS {
    // Person is the required base class. Student, Faculty and AdminStaff inherit from it.
    public ref class Person abstract {
    public:
        property Int64 PersonId;
        property String^ FirstName;
        property String^ LastName;
        property String^ OtherNames;
        property String^ Email;
        property String^ Phone;
        property String^ Gender;
        property DateTime DateOfBirth;
        property String^ Address;

        virtual String^ GetDisplayName() {
            String^ middle = String::IsNullOrWhiteSpace(OtherNames) ? "" : " " + OtherNames;
            return (FirstName + middle + " " + LastName)->Trim();
        }
        virtual String^ GetRoleDescription() abstract;
    };

    public ref class Student : Person {
    public:
        property String^ StudentNumber;
        property Int64 ProgrammeId;
        property String^ ProgrammeName;
        property DateTime AdmissionDate;
        property String^ Status;
        virtual String^ GetRoleDescription() override { return "Student"; }
    };

    public ref class Faculty : Person {
    public:
        property String^ EmployeeNumber;
        property Int64 DepartmentId;
        property String^ Title;
        property DateTime HireDate;
        property String^ Status;
        virtual String^ GetRoleDescription() override { return "Faculty"; }
    };

    public ref class AdminStaff : Person {
    public:
        property String^ EmployeeNumber;
        property Nullable<Int64> DepartmentId;
        property String^ JobTitle;
        property DateTime HireDate;
        property String^ Status;
        virtual String^ GetRoleDescription() override { return "Admin"; }
    };

    public ref class UserSession sealed {
    public:
        property Int64 UserId;
        property Int64 PersonId;
        property String^ Username;
        property String^ Role;
        property String^ FullName;
        property Person^ Profile;

        UserSession(Int64 userId, Int64 personId, String^ username, String^ role, String^ fullName, Person^ profile) {
            UserId = userId; PersonId = personId; Username = username;
            Role = role; FullName = fullName; Profile = profile;
        }
    };
}
