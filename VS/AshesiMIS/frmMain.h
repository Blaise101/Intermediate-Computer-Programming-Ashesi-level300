#pragma once
#include "user.h"
#include "frmDepartment.h"
#include "user.h"
#include "frmDepartment.h"
#include "frmProgrammes.h"
#include "frmCourses.h"

namespace AshesiMIS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Drawing::Text;

    public ref class frmMain : public System::Windows::Forms::Form
    {
    public:
        frmMain(User^ user)
        {
            InitializeComponent();
            this->currentUser = user;
            StyleMdiClient();

            tsbHome->Image = MakeGlyph(L"\u2302");
            tsbNew->Image = MakeGlyph(L"+");
            tsbFind->Image = MakeGlyph(L"\u2315");
            tsbRefresh->Image = MakeGlyph(L"\u21BB");
            tsbHelp->Image = MakeGlyph(L"\u24D8");
        }

    protected:
        ~frmMain()
        {
            if (components) delete components;
        }

    private:
        User^ currentUser;

        System::Windows::Forms::MenuStrip^ menuStrip1;
        System::Windows::Forms::ToolStripMenuItem^ mnuStudent;
        System::Windows::Forms::ToolStripMenuItem^ mnuFaculty;
        System::Windows::Forms::ToolStripMenuItem^ mnuAdministration;
        System::Windows::Forms::ToolStripMenuItem^ mnuSystemSetup;
        System::Windows::Forms::ToolStripMenuItem^ mnuAddDepartment;
        System::Windows::Forms::ToolStripMenuItem^ mnuAddProgramme;
        System::Windows::Forms::ToolStripMenuItem^ mnuAddCourse;

        System::Windows::Forms::ToolStrip^ toolStrip1;
        System::Windows::Forms::ToolStripButton^ tsbHome;
        System::Windows::Forms::ToolStripSeparator^ toolStripSeparator1;
        System::Windows::Forms::ToolStripButton^ tsbNew;
        System::Windows::Forms::ToolStripButton^ tsbFind;
        System::Windows::Forms::ToolStripButton^ tsbRefresh;
        System::Windows::Forms::ToolStripSeparator^ toolStripSeparator2;
        System::Windows::Forms::ToolStripButton^ tsbHelp;

        System::Windows::Forms::StatusStrip^ statusStrip1;
        System::Windows::Forms::ToolStripStatusLabel^ lblStatus;
        System::Windows::Forms::ToolStripStatusLabel^ lblAppName;
        System::ComponentModel::Container^ components;

        void StyleMdiClient()
        {
            for each (Control ^ c in this->Controls)
            {
                if (dynamic_cast<MdiClient^>(c) != nullptr)
                {
                    c->BackColor = System::Drawing::Color::FromArgb(170, 170, 170);
                    break;
                }
            }
        }

        static Bitmap^ MakeGlyph(String^ glyph)
        {
            Bitmap^ bmp = gcnew Bitmap(20, 20);
            Graphics^ g = Graphics::FromImage(bmp);
            g->Clear(System::Drawing::Color::Transparent);
            g->TextRenderingHint = TextRenderingHint::AntiAliasGridFit;

            System::Drawing::Font^ f = gcnew System::Drawing::Font(
                L"Segoe UI Symbol", 12.0f, FontStyle::Regular, GraphicsUnit::Point);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            SolidBrush^ b = gcnew SolidBrush(System::Drawing::Color::FromArgb(51, 51, 51));

            g->DrawString(glyph, f, b, RectangleF(0, 0, 20, 20), sf);

            delete b;
            delete sf;
            delete f;
            delete g;
            return bmp;
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();

            this->menuStrip1 = gcnew System::Windows::Forms::MenuStrip();
            this->mnuStudent = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuFaculty = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuAdministration = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuSystemSetup = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuAddDepartment = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuAddProgramme = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->mnuAddCourse = gcnew System::Windows::Forms::ToolStripMenuItem();

            this->toolStrip1 = gcnew System::Windows::Forms::ToolStrip();
            this->tsbHome = gcnew System::Windows::Forms::ToolStripButton();
            this->toolStripSeparator1 = gcnew System::Windows::Forms::ToolStripSeparator();
            this->tsbNew = gcnew System::Windows::Forms::ToolStripButton();
            this->tsbFind = gcnew System::Windows::Forms::ToolStripButton();
            this->tsbRefresh = gcnew System::Windows::Forms::ToolStripButton();
            this->toolStripSeparator2 = gcnew System::Windows::Forms::ToolStripSeparator();
            this->tsbHelp = gcnew System::Windows::Forms::ToolStripButton();

            this->statusStrip1 = gcnew System::Windows::Forms::StatusStrip();
            this->lblStatus = gcnew System::Windows::Forms::ToolStripStatusLabel();
            this->lblAppName = gcnew System::Windows::Forms::ToolStripStatusLabel();

            this->menuStrip1->SuspendLayout();
            this->toolStrip1->SuspendLayout();
            this->statusStrip1->SuspendLayout();
            this->SuspendLayout();

            // MenuStrip
            this->menuStrip1->BackColor = System::Drawing::Color::FromArgb(248, 248, 248);
            this->menuStrip1->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.75F);
            this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
            this->menuStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
            this->menuStrip1->Items->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(4) {
                this->mnuStudent, this->mnuFaculty,
                    this->mnuAdministration, this->mnuSystemSetup
            });
            this->menuStrip1->Location = System::Drawing::Point(0, 0);
            this->menuStrip1->Name = L"menuStrip1";
            this->menuStrip1->Padding = System::Windows::Forms::Padding(8, 3, 0, 3);
            this->menuStrip1->Size = System::Drawing::Size(962, 38);
            this->menuStrip1->TabIndex = 0;
            this->menuStrip1->Text = L"menuStrip1";

            // Student
            this->mnuStudent->Name = L"mnuStudent";
            this->mnuStudent->Padding = System::Windows::Forms::Padding(10, 0, 10, 0);
            this->mnuStudent->Size = System::Drawing::Size(104, 32);
            this->mnuStudent->Text = L"Student";

            // Faculty
            this->mnuFaculty->Name = L"mnuFaculty";
            this->mnuFaculty->Padding = System::Windows::Forms::Padding(10, 0, 10, 0);
            this->mnuFaculty->Size = System::Drawing::Size(97, 32);
            this->mnuFaculty->Text = L"Faculty";

            // Administration
            this->mnuAdministration->Name = L"mnuAdministration";
            this->mnuAdministration->Padding = System::Windows::Forms::Padding(10, 0, 10, 0);
            this->mnuAdministration->Size = System::Drawing::Size(166, 32);
            this->mnuAdministration->Text = L"Administration";

            // System Setup and its Add Department dropdown item
            this->mnuSystemSetup->Name = L"mnuSystemSetup";
            this->mnuSystemSetup->Padding = System::Windows::Forms::Padding(10, 0, 10, 0);
            this->mnuSystemSetup->Size = System::Drawing::Size(154, 32);
            this->mnuSystemSetup->Text = L"System Setup";
            this->mnuSystemSetup->DropDownItems->AddRange(
                gcnew cli::array<ToolStripItem^>(3) {
                this->mnuAddDepartment, this->mnuAddProgramme, this->mnuAddCourse
            });

            this->mnuAddProgramme->Name = L"mnuAddProgramme";
            this->mnuAddProgramme->Size = System::Drawing::Size(180, 22);
            this->mnuAddProgramme->Text = L"Add Programme";
            this->mnuAddProgramme->Click +=
                gcnew EventHandler(this, &frmMain::addProgrammeToolStripMenuItem_Click);

            this->mnuAddCourse->Name = L"mnuAddCourse";
            this->mnuAddCourse->Size = System::Drawing::Size(180, 22);
            this->mnuAddCourse->Text = L"Add Course";
            this->mnuAddCourse->Click +=
                gcnew EventHandler(this, &frmMain::addCourseToolStripMenuItem_Click);

            this->mnuAddDepartment->Name = L"mnuAddDepartment";
            this->mnuAddDepartment->Size = System::Drawing::Size(180, 22);
            this->mnuAddDepartment->Text = L"Add Department";
            this->mnuAddDepartment->Click +=
                gcnew System::EventHandler(this, &frmMain::addDepartmentToolStripMenuItem_Click);

            // ToolStrip
            this->toolStrip1->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
            this->toolStrip1->GripStyle = System::Windows::Forms::ToolStripGripStyle::Hidden;
            this->toolStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
            this->toolStrip1->Items->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(7) {
                this->tsbHome, this->toolStripSeparator1, this->tsbNew,
                    this->tsbFind, this->tsbRefresh, this->toolStripSeparator2,
                    this->tsbHelp
            });
            this->toolStrip1->Location = System::Drawing::Point(0, 38);
            this->toolStrip1->Name = L"toolStrip1";
            this->toolStrip1->Padding = System::Windows::Forms::Padding(14, 6, 14, 6);
            this->toolStrip1->RenderMode = System::Windows::Forms::ToolStripRenderMode::System;
            this->toolStrip1->Size = System::Drawing::Size(962, 46);
            this->toolStrip1->TabIndex = 1;
            this->toolStrip1->Text = L"toolStrip1";

            // Toolbar buttons (ImageAndText so the labels show next to the icons)
            this->tsbHome->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::ImageAndText;
            this->tsbHome->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsbHome->Name = L"tsbHome";
            this->tsbHome->Size = System::Drawing::Size(65, 29);
            this->tsbHome->Text = L"Home";
            this->tsbHome->ToolTipText = L"Home";

            this->toolStripSeparator1->Name = L"toolStripSeparator1";
            this->toolStripSeparator1->Size = System::Drawing::Size(6, 34);

            this->tsbNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::ImageAndText;
            this->tsbNew->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsbNew->Name = L"tsbNew";
            this->tsbNew->Size = System::Drawing::Size(51, 29);
            this->tsbNew->Text = L"New";
            this->tsbNew->ToolTipText = L"New";
            this->tsbNew->Click += gcnew System::EventHandler(this, &frmMain::tsbNew_Click);

            this->tsbFind->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::ImageAndText;
            this->tsbFind->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsbFind->Name = L"tsbFind";
            this->tsbFind->Size = System::Drawing::Size(50, 29);
            this->tsbFind->Text = L"Find";
            this->tsbFind->ToolTipText = L"Find";

            this->tsbRefresh->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::ImageAndText;
            this->tsbRefresh->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsbRefresh->Name = L"tsbRefresh";
            this->tsbRefresh->Size = System::Drawing::Size(74, 29);
            this->tsbRefresh->Text = L"Refresh";
            this->tsbRefresh->ToolTipText = L"Refresh";

            this->toolStripSeparator2->Name = L"toolStripSeparator2";
            this->toolStripSeparator2->Size = System::Drawing::Size(6, 34);

            this->tsbHelp->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::ImageAndText;
            this->tsbHelp->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsbHelp->Name = L"tsbHelp";
            this->tsbHelp->Size = System::Drawing::Size(53, 29);
            this->tsbHelp->Text = L"Help";
            this->tsbHelp->ToolTipText = L"Help";

            // StatusStrip
            this->statusStrip1->BackColor = System::Drawing::Color::FromArgb(242, 242, 242);
            this->statusStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
            this->statusStrip1->Items->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) { this->lblStatus, this->lblAppName });
            this->statusStrip1->Location = System::Drawing::Point(0, 620);
            this->statusStrip1->Name = L"statusStrip1";
            this->statusStrip1->Padding = System::Windows::Forms::Padding(2, 0, 21, 0);
            this->statusStrip1->Size = System::Drawing::Size(962, 32);
            this->statusStrip1->TabIndex = 2;
            this->statusStrip1->Text = L"statusStrip1";

            this->lblStatus->Name = L"lblStatus";
            this->lblStatus->Size = System::Drawing::Size(840, 25);
            this->lblStatus->Spring = true;
            this->lblStatus->Text = L"Ready";
            this->lblStatus->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;

            this->lblAppName->Name = L"lblAppName";
            this->lblAppName->Size = System::Drawing::Size(99, 25);
            this->lblAppName->Text = L"Ashesi MIS";

            // Main form
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(170, 170, 170);
            this->ClientSize = System::Drawing::Size(962, 652);
            this->Controls->Add(this->statusStrip1);
            this->Controls->Add(this->toolStrip1);
            this->Controls->Add(this->menuStrip1);
            this->IsMdiContainer = true;
            this->MainMenuStrip = this->menuStrip1;
            this->Margin = System::Windows::Forms::Padding(4, 5, 4, 5);
            this->MinimumSize = System::Drawing::Size(640, 480);
            this->Name = L"frmMain";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Ashesi MIS";
            this->Load += gcnew System::EventHandler(this, &frmMain::frmMain_Load);

            this->menuStrip1->ResumeLayout(false);
            this->menuStrip1->PerformLayout();
            this->toolStrip1->ResumeLayout(false);
            this->toolStrip1->PerformLayout();
            this->statusStrip1->ResumeLayout(false);
            this->statusStrip1->PerformLayout();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

    private:
        System::Void frmMain_Load(System::Object^ sender, System::EventArgs^ e)
        {
        }

        System::Void tsbNew_Click(System::Object^ sender, System::EventArgs^ e)
        {
        }

        System::Void addDepartmentToolStripMenuItem_Click(
            System::Object^ sender, System::EventArgs^ e)
        {
            // Open as an MDI child inside the grey workspace
            frmDepartment^ frmDept = gcnew frmDepartment();
            frmDept->MdiParent = this;
            frmDept->Show();
        }
        System::Void addProgrammeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            frmProgrammes^ f = gcnew frmProgrammes();
            f->MdiParent = this;
            f->Show();
        }

        System::Void addCourseToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            frmCourses^ f = gcnew frmCourses();
            f->MdiParent = this;
            f->Show();
        }
    };
}
