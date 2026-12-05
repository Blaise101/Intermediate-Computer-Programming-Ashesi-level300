#pragma once
#include "Models.h"
#include "Services.h"
using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace UARMS {
    // Sign-in screen: split brand panel + centred card. The brand panel collapses on narrow windows.
    public ref class LoginForm : Form {
    private:
        TextBox^ _username;
        TextBox^ _password;
        Label^ _message;
        Button^ _loginButton;
        CheckBox^ _showPassword;
        TableLayoutPanel^ _split;
        System::Windows::Forms::Timer^ _fadeTimer;
        int _failedAttempts;
        DateTime _lockedUntil;
        void LoginClicked(Object^ sender, EventArgs^ e);
        void TestClicked(Object^ sender, EventArgs^ e);
        void ShowPasswordChanged(Object^ sender, EventArgs^ e);
        void DemoFillClicked(Object^ sender, EventArgs^ e);
        void FormResized(Object^ sender, EventArgs^ e);
        void FadeTick(Object^ sender, EventArgs^ e);
    public:
        LoginForm();
    };

    // Add/Edit dialog. Inputs are chosen from FieldSpec::Kind (lookup, choice, date, flag, number or text).
    public ref class RecordEditorForm : Form {
    private:
        EntitySpec^ _spec;
        List<Control^>^ _inputs;
        Button^ _save;
        String^ ReadField(int index);
        void SaveClicked(Object^ sender, EventArgs^ e);
    public:
        RecordEditorForm(EntitySpec^ spec, DataGridViewRow^ existingRow);
        property array<Object^>^ Values { array<Object^>^ get(); }
    };

    public ref class LoginCreationForm : Form {
    private:
        ComboBox^ _personId;
        TextBox^ _username;
        TextBox^ _password;
        ComboBox^ _role;
        void SaveClicked(Object^ sender, EventArgs^ e);
    public:
        LoginCreationForm();
        property Int64 PersonId { Int64 get(); }
        property String^ Username { String^ get(); }
        property String^ Password { String^ get(); }
        property String^ Role { String^ get(); }
    };

    public ref class DashboardForm : Form {
    private:
        UserSession^ _session;
        TabControl^ _tabs;
        Panel^ _adminSidebar;
        TabPage^ _adminOverviewPage;
        List<Button^>^ _adminNavButtons;
        ComboBox^ _entityPicker;
        TextBox^ _adminSearch;
        Label^ _adminHeading;
        Label^ _adminSubheading;
        Label^ _adminCount;
        DataGridView^ _adminGrid;
        DataGridView^ _reportGrid;
        ComboBox^ _reportPicker;
        TextBox^ _reportStudentNumber;
        FlowLayoutPanel^ _summaryPanel;
        DataGridView^ _sectionsGrid;
        DataGridView^ _rosterGrid;
        ComboBox^ _gradeLetter;
        TextBox^ _gradeScore;
        TextBox^ _gradeFeedback;
        DataGridView^ _availableGrid;
        DataGridView^ _currentGrid;
        DataGridView^ _transcriptGrid;
        DataGridView^ _feesGrid;
        Label^ _statusLabel;
        System::Windows::Forms::Timer^ _fadeTimer;

        DataGridView^ MakeGrid();
        Button^ MakeButton(String^ text, EventHandler^ handler, int kind);
        Panel^ MakeMetricCard(String^ heading, String^ value, String^ caption, Color accent);
        Label^ MakeCaption(String^ text);
        void GridBound(Object^ sender, DataGridViewBindingCompleteEventArgs^ e);
        void FadeTick(Object^ sender, EventArgs^ e);
        void RefreshSummary();
        void InitializeAdminSidebar();
        void InitializeAdminOverview();
        void AddAdminNavHeading(FlowLayoutPanel^ parent, String^ heading);
        void AddAdminNavItem(FlowLayoutPanel^ parent, String^ label, String^ target);
        void AdminNavigationClicked(Object^ sender, EventArgs^ e);
        void InitializeAdminTabs();
        void InitializeAdminReports();
        void InitializeFacultyTabs();
        void InitializeStudentTabs();
        void LoadAdminGrid();
        void AdminEntityChanged(Object^ sender, EventArgs^ e);
        void AdminAdd(Object^ sender, EventArgs^ e);
        void AdminEdit(Object^ sender, EventArgs^ e);
        void AdminDeactivate(Object^ sender, EventArgs^ e);
        void AdminRefresh(Object^ sender, EventArgs^ e);
        void AdminSearch(Object^ sender, EventArgs^ e);
        void AdminClearSearch(Object^ sender, EventArgs^ e);
        void AdminSearchKeyPress(Object^ sender, KeyPressEventArgs^ e);
        void AdminGridDoubleClick(Object^ sender, DataGridViewCellEventArgs^ e);
        void AdminExport(Object^ sender, EventArgs^ e);
        void AdminCreateLogin(Object^ sender, EventArgs^ e);
        void RunReport(Object^ sender, EventArgs^ e);
        void ExportReport(Object^ sender, EventArgs^ e);
        void ReportPickerChanged(Object^ sender, EventArgs^ e);
        void LoadFacultySections();
        void FacultySectionChanged(Object^ sender, EventArgs^ e);
        void SaveFacultyGrade(Object^ sender, EventArgs^ e);
        void ExportRoster(Object^ sender, EventArgs^ e);
        void LoadStudentRegistration();
        void EnrollStudent(Object^ sender, EventArgs^ e);
        void DropCourse(Object^ sender, EventArgs^ e);
        void LoadStudentTranscript();
        void RefreshStudentData(Object^ sender, EventArgs^ e);
        void ExportTranscript(Object^ sender, EventArgs^ e);
        void Logout(Object^ sender, EventArgs^ e);
        void ShowError(Exception^ ex);
    public:
        DashboardForm(UserSession^ session);
    };
}
