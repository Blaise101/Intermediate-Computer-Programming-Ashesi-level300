
#pragma once

namespace AshesiMIS
{
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmMain : public Form
    {
    public:
        frmMain(void)
        {
            InitializeComponent();
        }

    protected:
        ~frmMain()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        IContainer^ components;

        MenuStrip^ menuStrip1;
        ToolStrip^ toolStrip1;

        ToolStripMenuItem^ studentMenu;
        ToolStripMenuItem^ facultyMenu;
        ToolStripMenuItem^ administrationMenu;
        ToolStripMenuItem^ systemSetupMenu;

        ToolStripButton^ dashboardButton;

    private:
        void InitializeComponent(void)
        {
            this->components = gcnew Container();

            this->menuStrip1 = gcnew MenuStrip();
            this->toolStrip1 = gcnew ToolStrip();

            this->studentMenu = gcnew ToolStripMenuItem();
            this->facultyMenu = gcnew ToolStripMenuItem();
            this->administrationMenu = gcnew ToolStripMenuItem();
            this->systemSetupMenu = gcnew ToolStripMenuItem();

            this->dashboardButton = gcnew ToolStripButton();

            // Main form
            this->SuspendLayout();

            this->Text = L"Ashesi MIS";
            this->Name = L"frmMain";
            this->IsMdiContainer = true;
            this->WindowState = FormWindowState::Maximized;
            this->StartPosition = FormStartPosition::CenterScreen;

            // Menu items
            this->studentMenu->Text = L"Student";
            this->facultyMenu->Text = L"Faculty";
            this->administrationMenu->Text = L"Administration";
            this->systemSetupMenu->Text = L"System Setup";

            this->menuStrip1->Items->Add(this->studentMenu);
            this->menuStrip1->Items->Add(this->facultyMenu);
            this->menuStrip1->Items->Add(this->administrationMenu);
            this->menuStrip1->Items->Add(this->systemSetupMenu);

            // ToolStrip
            this->dashboardButton->Text = L"Dashboard";
            this->dashboardButton->Image =
                SystemIcons::Application->ToBitmap();

            this->dashboardButton->DisplayStyle =
                ToolStripItemDisplayStyle::ImageAndText;

            this->toolStrip1->Items->Add(this->dashboardButton);

            // Position controls
            this->menuStrip1->Location = Point(0, 0);
            this->menuStrip1->Dock = DockStyle::Top;

            this->toolStrip1->Location = Point(0, 24);
            this->toolStrip1->Dock = DockStyle::Top;

            // Add controls
            this->Controls->Add(this->toolStrip1);
            this->Controls->Add(this->menuStrip1);

            this->MainMenuStrip = this->menuStrip1;

            this->ResumeLayout(false);
            this->PerformLayout();
        }
    };
}
