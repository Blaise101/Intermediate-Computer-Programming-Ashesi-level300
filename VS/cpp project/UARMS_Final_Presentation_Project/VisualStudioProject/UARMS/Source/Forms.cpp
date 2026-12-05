#include "..\Include\UARMS\Forms.h"
#include "..\Include\UARMS\Database.h"
using namespace UARMS;
using namespace System::Globalization;
using namespace System::IO;
using namespace System::Text;
using namespace System::Data;

// ---------------------------------------------------------------------------------------------
// Theme helpers. Fully-qualified helper functions avoid name clashes with Form/Control properties.
// ---------------------------------------------------------------------------------------------
static Color Ink() { return Color::FromArgb(15, 23, 42); }
static Color InkSoft() { return Color::FromArgb(30, 41, 59); }
static Color Accent() { return Color::FromArgb(79, 70, 229); }
static Color AccentHover() { return Color::FromArgb(99, 102, 241); }
static Color AccentDown() { return Color::FromArgb(67, 56, 202); }
static Color Canvas() { return Color::FromArgb(241, 245, 249); }
static Color Hairline() { return Color::FromArgb(226, 232, 240); }
static Color Muted() { return Color::FromArgb(100, 116, 139); }
static Color Danger() { return Color::FromArgb(220, 38, 38); }
static Color Success() { return Color::FromArgb(22, 163, 74); }
static System::Windows::Forms::Padding Pad(int l, int t, int r, int b) { return System::Windows::Forms::Padding(l, t, r, b); }
static System::Windows::Forms::Padding Pad(int all) { return System::Windows::Forms::Padding(all); }
static Drawing::Size Sz(int w, int h) { return Drawing::Size(w, h); }
static Drawing::Font^ Fnt(float size, bool bold) {
    return gcnew Drawing::Font("Segoe UI", size, bold ? FontStyle::Bold : FontStyle::Regular);
}
static String^ Dash() { return Char::ConvertFromUtf32(0x2014); }
static String^ Bullet() { return Char::ConvertFromUtf32(0x2022); }

// kind: 0 = secondary, 1 = primary, 2 = danger
static void StyleButton(Button^ button, int kind) {
    button->FlatStyle = FlatStyle::Flat;
    button->FlatAppearance->BorderSize = (kind == 0) ? 1 : 0;
    Color back = Color::White; Color hover = Color::White; Color down = Color::White; Color fore = Ink();
    if (kind == 1) { back = Accent(); hover = AccentHover(); down = AccentDown(); fore = Color::White; }
    else if (kind == 2) { back = Danger(); hover = Color::FromArgb(239, 68, 68); down = Color::FromArgb(185, 28, 28); fore = Color::White; }
    else { hover = Color::FromArgb(241, 245, 249); down = Hairline(); button->FlatAppearance->BorderColor = Color::FromArgb(203, 213, 225); }
    button->BackColor = back;
    button->FlatAppearance->MouseOverBackColor = hover;
    button->FlatAppearance->MouseDownBackColor = down;
    button->ForeColor = fore;
    button->Font = Fnt(9.0f, true);
    button->Cursor = Cursors::Hand;
    button->Padding = Pad(12, 5, 12, 5);
    button->Height = 36;
    button->AutoSize = true;
}

static String^ PrettyHeader(String^ name) {
    String^ text = CultureInfo::CurrentCulture->TextInfo->ToTitleCase(name->Replace("_", " "));
    if (text->EndsWith(" Id", StringComparison::Ordinal)) text = text->Substring(0, text->Length - 3) + " ID";
    return text->Replace("Cgpa", "CGPA")->Replace("Gpa", "GPA");
}

static String^ Money(Object^ value) {
    if (value == nullptr || Convert::IsDBNull(value)) return "0.00";
    Decimal d = Convert::ToDecimal(value);
    return d.ToString("N2", CultureInfo::CurrentCulture);
}

static String^ Gpa(Object^ value) {
    if (value == nullptr || Convert::IsDBNull(value)) return Dash();
    Decimal d = Convert::ToDecimal(value);
    return d.ToString("0.00", CultureInfo::InvariantCulture);
}

static String^ FriendlyMessage(Exception^ ex) {
    String^ m = ex->Message;
    if (m->IndexOf("Duplicate entry", StringComparison::OrdinalIgnoreCase) >= 0)
        return "A record with the same unique value (for example a code, number, email or username) already exists.";
    if (m->IndexOf("foreign key constraint", StringComparison::OrdinalIgnoreCase) >= 0)
        return "This action conflicts with related records. The database protects enrolments, grades and fees, so linked records must be removed or reassigned first.";
    if (m->IndexOf("constraint", StringComparison::OrdinalIgnoreCase) >= 0 && m->IndexOf("fail", StringComparison::OrdinalIgnoreCase) >= 0)
        return "A value breaks a database rule (for example a score outside 0-100, or a paid amount above the fee amount).\n\nDetails: " + m;
    if (m->IndexOf("Incorrect", StringComparison::OrdinalIgnoreCase) >= 0 || m->IndexOf("Data truncated", StringComparison::OrdinalIgnoreCase) >= 0)
        return "One of the values has an invalid format. Check dates (YYYY-MM-DD), numbers and choices.\n\nDetails: " + m;
    return m;
}

static String^ CsvEscape(String^ value) {
    if (value == nullptr) return "";
    if (value->StartsWith("=") || value->StartsWith("@")) value = "'" + value;
    String^ v = value->Replace("\"", "\"\"");
    if (v->Contains(",") || v->Contains("\"") || v->Contains("\n") || v->Contains("\r")) return "\"" + v + "\"";
    return v;
}

static String^ CellText(Object^ value) {
    if (value == nullptr || Convert::IsDBNull(value)) return "";
    DateTime^ when = dynamic_cast<DateTime^>(value);
    if (when != nullptr) {
        String^ format = "yyyy-MM-dd HH:mm";
        if (when->TimeOfDay.Ticks == 0) format = "yyyy-MM-dd";
        return when->ToString(format);
    }
    return Convert::ToString(value, CultureInfo::InvariantCulture);
}

// Exports the visible grid to a UTF-8 CSV file that opens directly in Excel.
static void ExportGridToCsv(IWin32Window^ owner, DataGridView^ grid, String^ baseName) {
    if (grid == nullptr || grid->Rows->Count == 0) {
        MessageBox::Show(owner, "There is no data to export. Load a list or run a report first.", "Export", MessageBoxButtons::OK, MessageBoxIcon::Information);
        return;
    }
    SaveFileDialog^ dialog = gcnew SaveFileDialog();
    dialog->Title = "Export to CSV";
    dialog->Filter = "CSV file (*.csv)|*.csv";
    dialog->FileName = baseName + "_" + DateTime::Now.ToString("yyyyMMdd_HHmm") + ".csv";
    if (dialog->ShowDialog(owner) != System::Windows::Forms::DialogResult::OK) return;
    StreamWriter^ writer = gcnew StreamWriter(dialog->FileName, false, gcnew UTF8Encoding(true));
    try {
        List<String^>^ cells = gcnew List<String^>();
        for each (DataGridViewColumn ^ column in grid->Columns)
            if (column->Visible) cells->Add(CsvEscape(column->HeaderText));
        writer->WriteLine(String::Join(",", cells->ToArray()));
        for each (DataGridViewRow ^ row in grid->Rows) {
            cells->Clear();
            for each (DataGridViewColumn ^ column in grid->Columns) {
                if (!column->Visible) continue;
                cells->Add(CsvEscape(CellText(row->Cells[column->Index]->Value)));
            }
            writer->WriteLine(String::Join(",", cells->ToArray()));
        }
    }
    finally { delete writer; }
    MessageBox::Show(owner, "Exported " + grid->Rows->Count.ToString() + " rows to:\n" + dialog->FileName, "Export complete", MessageBoxButtons::OK, MessageBoxIcon::Information);
}

static String^ EntityBlurb(String^ key) {
    if (key == "Persons") return "Common identity details shared by students, faculty and administrators.";
    if (key == "Students") return "Student records linked to a person and a programme.";
    if (key == "Faculty") return "Academic staff records linked to a person and a department.";
    if (key == "Admin Staff") return "Administrative staff records linked to a person.";
    if (key == "Users") return "Login accounts and roles. Use Create login to set a secure password.";
    if (key == "Departments") return "Academic departments.";
    if (key == "Programmes") return "Degree programmes and required graduation credits.";
    if (key == "Courses") return "Course catalogue with credits and level.";
    if (key == "Course Sections") return "Course offerings per semester with lecturer and capacity.";
    if (key == "Semesters") return "Academic terms. Exactly one should be marked current.";
    if (key == "Enrollments") return "Student registrations in course sections.";
    if (key == "Grades") return "Recorded grades. Faculty normally enter these from their own workspace.";
    if (key == "Fees") return "Fee records and payment status per student and semester.";
    if (key == "Graduation Classes") return "CGPA thresholds used to classify graduates.";
    return "";
}

// ---------------------------------------------------------------------------------------------
// LoginForm
// ---------------------------------------------------------------------------------------------
LoginForm::LoginForm() {
    _failedAttempts = 0;
    _lockedUntil = DateTime::MinValue;
    Text = "UARMS | Sign in";
    StartPosition = FormStartPosition::CenterScreen;
    AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
    MinimumSize = Sz(780, 580);
    ClientSize = Sz(1040, 660);
    BackColor = Canvas();
    Font = Fnt(10.0f, false);
    Opacity = 0.0;

    _split = gcnew TableLayoutPanel();
    _split->Dock = DockStyle::Fill;
    _split->ColumnCount = 2; _split->RowCount = 1;
    _split->Margin = Pad(0); _split->Padding = Pad(0);
    _split->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 45.0f));
    _split->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 55.0f));
    _split->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

    // ---- brand panel (left) ----
    Panel^ brand = gcnew Panel();
    brand->Dock = DockStyle::Fill; brand->BackColor = Ink(); brand->Margin = Pad(0);
    TableLayoutPanel^ brandCenter = gcnew TableLayoutPanel();
    brandCenter->Dock = DockStyle::Fill; brandCenter->ColumnCount = 1; brandCenter->RowCount = 1;
    brandCenter->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    brandCenter->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    Panel^ brandBox = gcnew Panel();
    brandBox->Height = 320; brandBox->Width = 340;
    brandBox->Anchor = AnchorStyles::Left | AnchorStyles::Right;
    brandBox->Margin = Pad(48, 0, 24, 0);
    Panel^ bar = gcnew Panel(); bar->BackColor = AccentHover(); bar->Location = Point(0, 0); bar->Size = Sz(52, 5);
    brandBox->Controls->Add(bar);
    Label^ logo = gcnew Label(); logo->Text = "UARMS"; logo->ForeColor = Color::White; logo->Font = Fnt(36.0f, true);
    logo->AutoSize = true; logo->Location = Point(0, 22);
    brandBox->Controls->Add(logo);
    Label^ tag = gcnew Label(); tag->Text = "University Academic Record Management System";
    tag->ForeColor = Color::FromArgb(203, 213, 225); tag->Font = Fnt(12.0f, false);
    tag->AutoSize = false; tag->Location = Point(2, 100); tag->Size = Sz(320, 52);
    brandBox->Controls->Add(tag);
    array<String^>^ points = gcnew array<String^>{
        "Role-based access for Admin, Faculty and Students",
        "PBKDF2 password hashing and an audit trail",
        "Transcripts, GPA and graduation class reports" };
    for (int i = 0; i < points->Length; ++i) {
        Label^ item = gcnew Label(); item->Text = Bullet() + "  " + points[i];
        item->ForeColor = Color::FromArgb(148, 163, 184); item->Font = Fnt(9.5f, false);
        item->AutoSize = false; item->AutoEllipsis = true; item->Location = Point(2, 190 + i * 32); item->Size = Sz(330, 26);
        item->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
        brandBox->Controls->Add(item);
    }
    brandCenter->Controls->Add(brandBox, 0, 0);
    brand->Controls->Add(brandCenter);

    // ---- sign-in card (right) ----
    Panel^ right = gcnew Panel(); right->Dock = DockStyle::Fill; right->BackColor = Canvas(); right->Margin = Pad(0);
    TableLayoutPanel^ rightCenter = gcnew TableLayoutPanel();
    rightCenter->Dock = DockStyle::Fill; rightCenter->ColumnCount = 1; rightCenter->RowCount = 1;
    rightCenter->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    rightCenter->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    Panel^ card = gcnew Panel();
    card->Size = Sz(400, 500); card->Anchor = AnchorStyles::None; card->BackColor = Color::White; card->Margin = Pad(0);

    Label^ title = gcnew Label(); title->Text = "Welcome back"; title->Font = Fnt(20.0f, true); title->ForeColor = Ink();
    title->AutoSize = true; title->Location = Point(28, 24); card->Controls->Add(title);
    Label^ subtitle = gcnew Label(); subtitle->Text = "Sign in to your UARMS workspace"; subtitle->Font = Fnt(9.5f, false);
    subtitle->ForeColor = Muted(); subtitle->AutoSize = true; subtitle->Location = Point(30, 66); card->Controls->Add(subtitle);

    Label^ userLabel = gcnew Label(); userLabel->Text = "Username"; userLabel->Font = Fnt(9.0f, true); userLabel->AutoSize = true;
    userLabel->Location = Point(30, 108); card->Controls->Add(userLabel);
    _username = gcnew TextBox(); _username->Location = Point(30, 130); _username->Width = 340; _username->Font = Fnt(11.0f, false);
    card->Controls->Add(_username);
    Label^ passLabel = gcnew Label(); passLabel->Text = "Password"; passLabel->Font = Fnt(9.0f, true); passLabel->AutoSize = true;
    passLabel->Location = Point(30, 174); card->Controls->Add(passLabel);
    _password = gcnew TextBox(); _password->Location = Point(30, 196); _password->Width = 340; _password->Font = Fnt(11.0f, false);
    _password->UseSystemPasswordChar = true; card->Controls->Add(_password);
    _showPassword = gcnew CheckBox(); _showPassword->Text = "Show password"; _showPassword->AutoSize = true;
    _showPassword->Location = Point(30, 234); _showPassword->ForeColor = Muted();
    _showPassword->CheckedChanged += gcnew EventHandler(this, &LoginForm::ShowPasswordChanged);
    card->Controls->Add(_showPassword);

    _loginButton = gcnew Button(); _loginButton->Text = "Sign in";
    StyleButton(_loginButton, 1); _loginButton->AutoSize = false; _loginButton->Size = Sz(340, 42); _loginButton->Location = Point(30, 266);
    _loginButton->Click += gcnew EventHandler(this, &LoginForm::LoginClicked);
    card->Controls->Add(_loginButton);
    Button^ testButton = gcnew Button(); testButton->Text = "Test database connection";
    StyleButton(testButton, 0); testButton->AutoSize = false; testButton->Size = Sz(340, 34); testButton->Location = Point(30, 318);
    testButton->Click += gcnew EventHandler(this, &LoginForm::TestClicked);
    card->Controls->Add(testButton);

    _message = gcnew Label(); _message->Text = "Use a demo account below, or enter your own credentials.";
    _message->Location = Point(30, 362); _message->Size = Sz(340, 44); _message->ForeColor = Muted(); _message->Font = Fnt(8.5f, false);
    card->Controls->Add(_message);

    Label^ demoLabel = gcnew Label(); demoLabel->Text = "QUICK DEMO SIGN-IN"; demoLabel->Font = Fnt(7.5f, true);
    demoLabel->ForeColor = Muted(); demoLabel->AutoSize = true; demoLabel->Location = Point(30, 420); card->Controls->Add(demoLabel);
    array<String^>^ names = gcnew array<String^>{ "Admin", "Faculty", "Student" };
    array<String^>^ creds = gcnew array<String^>{ "admin|Admin@12345", "faculty|Faculty@12345", "student|Student@12345" };
    for (int i = 0; i < 3; ++i) {
        Button^ demo = gcnew Button(); demo->Text = names[i]; demo->Tag = creds[i];
        StyleButton(demo, 0); demo->AutoSize = false; demo->Size = Sz(106, 34); demo->Location = Point(30 + i * 117, 444);
        demo->Click += gcnew EventHandler(this, &LoginForm::DemoFillClicked);
        card->Controls->Add(demo);
    }
    rightCenter->Controls->Add(card, 0, 0);
    right->Controls->Add(rightCenter);

    _split->Controls->Add(brand, 0, 0);
    _split->Controls->Add(right, 1, 0);
    Controls->Add(_split);
    AcceptButton = _loginButton;

    Resize += gcnew EventHandler(this, &LoginForm::FormResized);
    _fadeTimer = gcnew System::Windows::Forms::Timer();
    _fadeTimer->Interval = 15;
    _fadeTimer->Tick += gcnew EventHandler(this, &LoginForm::FadeTick);
    _fadeTimer->Start();
}

void LoginForm::FadeTick(Object^ sender, EventArgs^ e) {
    double next = Opacity + 0.12;
    if (next >= 1.0) { Opacity = 1.0; _fadeTimer->Stop(); }
    else Opacity = next;
}

void LoginForm::FormResized(Object^ sender, EventArgs^ e) {
    bool narrow = ClientSize.Width < 900;
    _split->ColumnStyles[0]->Width = narrow ? 0.0f : 45.0f;
    _split->ColumnStyles[1]->Width = narrow ? 100.0f : 55.0f;
}

void LoginForm::ShowPasswordChanged(Object^ sender, EventArgs^ e) {
    _password->UseSystemPasswordChar = !_showPassword->Checked;
}

void LoginForm::DemoFillClicked(Object^ sender, EventArgs^ e) {
    Button^ clicked = dynamic_cast<Button^>(sender);
    if (clicked == nullptr || clicked->Tag == nullptr) return;
    array<String^>^ parts = Convert::ToString(clicked->Tag)->Split('|');
    _username->Text = parts[0];
    _password->Text = parts[1];
    _message->Text = "Demo credentials filled in. Press Sign in.";
    _message->ForeColor = Muted();
    _loginButton->Focus();
}

void LoginForm::LoginClicked(Object^ sender, EventArgs^ e) {
    try {
        if (DateTime::Compare(DateTime::Now, _lockedUntil) < 0) {
            int wait = (int)Math::Ceiling(_lockedUntil.Subtract(DateTime::Now).TotalSeconds);
            _message->Text = "Too many failed attempts. Try again in " + wait.ToString() + " seconds.";
            _message->ForeColor = Danger();
            return;
        }
        UserSession^ session = AuthService::Login(_username->Text, _password->Text);
        if (session == nullptr) {
            _failedAttempts++;
            AuditService::Log(0, "LOGIN_FAILED", "users", nullptr, "Failed sign-in for username '" + _username->Text->Trim() + "'");
            if (_failedAttempts >= 5) {
                _failedAttempts = 0;
                _lockedUntil = DateTime::Now.AddSeconds(30);
                _message->Text = "Too many failed attempts. Sign-in is paused for 30 seconds.";
            }
            else _message->Text = "Login failed. Check the username, password or account status.";
            _message->ForeColor = Danger();
            return;
        }
        _failedAttempts = 0;
        AuditService::Log(session->UserId, "LOGIN", "users", session->UserId.ToString(), "Signed in as " + session->Role);
        // Keep this form alive while the dashboard is open so another account can sign in after logout.
        Hide();
        DashboardForm^ dashboard = gcnew DashboardForm(session);
        dashboard->ShowDialog(this);
        delete dashboard;

        _username->Clear();
        _password->Clear();
        _message->Text = "You have signed out. Sign in with another account.";
        _message->ForeColor = Success();
        Show();
        Activate();
        _username->Focus();
    }
    catch (Exception^ ex) {
        Show();
        Activate();
        _message->Text = ex->Message;
        _message->ForeColor = Danger();
    }
}

void LoginForm::TestClicked(Object^ sender, EventArgs^ e) {
    try {
        Database::TestConnection();
        _message->Text = "Database connection successful.";
        _message->ForeColor = Success();
    }
    catch (Exception^ ex) {
        _message->Text = ex->Message;
        _message->ForeColor = Danger();
    }
}

// ---------------------------------------------------------------------------------------------
// RecordEditorForm: typed inputs (lookup / choice / date / yes-no / number / text)
// ---------------------------------------------------------------------------------------------
RecordEditorForm::RecordEditorForm(EntitySpec^ spec, DataGridViewRow^ existingRow) {
    _spec = spec;
    _inputs = gcnew List<Control^>();
    Text = String::Concat(existingRow == nullptr ? "Add " : "Edit ", spec->Key);
    StartPosition = FormStartPosition::CenterParent;
    AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
    MinimumSize = Sz(640, 480); Size = Sz(780, 700);
    BackColor = Color::White; Font = Fnt(9.5f, false);

    TableLayoutPanel^ layout = gcnew TableLayoutPanel();
    layout->Dock = DockStyle::Fill; layout->ColumnCount = 1; layout->RowCount = 3;
    layout->Margin = Pad(0); layout->Padding = Pad(0);
    layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 72.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 64.0f));

    Panel^ head = gcnew Panel(); head->Dock = DockStyle::Fill; head->BackColor = Canvas();
    Label^ title = gcnew Label(); title->Text = Text; title->Font = Fnt(15.0f, true); title->ForeColor = Ink();
    title->AutoSize = true; title->Location = Point(20, 10); head->Controls->Add(title);
    Label^ note = gcnew Label();
    note->Text = "Fields marked * are required. Pick related records from the lists; the database validates every value.";
    note->ForeColor = Muted(); note->Font = Fnt(8.5f, false); note->AutoSize = true; note->Location = Point(22, 44);
    head->Controls->Add(note);
    layout->Controls->Add(head, 0, 0);

    Panel^ host = gcnew Panel(); host->Dock = DockStyle::Fill; host->AutoScroll = true; host->BackColor = Color::White;
    host->Padding = Pad(20, 10, 20, 10);
    TableLayoutPanel^ grid = gcnew TableLayoutPanel();
    grid->Dock = DockStyle::Top; grid->AutoSize = true;
    grid->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
    grid->ColumnCount = 2; grid->RowCount = spec->Fields->Length * 2;
    grid->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 190.0f));
    grid->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));

    for (int i = 0; i < spec->Fields->Length; ++i) {
        FieldSpec^ field = spec->Fields[i];
        Object^ value = nullptr;
        if (existingRow != nullptr && existingRow->DataGridView->Columns->Contains(field->Name))
            value = existingRow->Cells[field->Name]->Value;
        bool hasValue = (value != nullptr && !Convert::IsDBNull(value));
        bool lockedKey = (existingRow != nullptr && String::Equals(field->Name, spec->PrimaryKey, StringComparison::OrdinalIgnoreCase));
        Control^ input = nullptr;
        String^ kind = lockedKey ? "text" : field->Kind;

        if (kind == "lookup") {
            DataTable^ items = nullptr;
            try { items = AdminCrudService::LoadLookup(field->LookupSql); } catch (Exception^) { items = nullptr; }
            if (items != nullptr) {
                if (field->Nullable) {
                    DataRow^ blank = items->NewRow();
                    blank["label"] = "(none)";
                    items->Rows->InsertAt(blank, 0);
                }
                ComboBox^ box = gcnew ComboBox();
                box->DropDownStyle = ComboBoxStyle::DropDownList;
                box->DataSource = items; box->DisplayMember = "label"; box->ValueMember = "id";
                if (hasValue) {
                    String^ wanted = Convert::ToString(value, CultureInfo::InvariantCulture);
                    int found = -1;
                    for (int k = 0; k < items->Rows->Count; ++k) {
                        Object^ id = items->Rows[k]["id"];
                        if (!Convert::IsDBNull(id) && Convert::ToString(id, CultureInfo::InvariantCulture) == wanted) { found = k; break; }
                    }
                    box->SelectedIndex = found;
                    if (found < 0) box->Tag = value;   // keep the stored value if it is not in the list
                }
                else if (box->Items->Count > 0) box->SelectedIndex = 0;
                input = box;
            }
            else kind = "text";
        }
        else if (kind == "choice") {
            ComboBox^ box = gcnew ComboBox(); box->DropDownStyle = ComboBoxStyle::DropDownList;
            if (field->Nullable) box->Items->Add("");
            for each (String ^ option in field->Options->Split('|')) box->Items->Add(option);
            int found = -1;
            if (hasValue) {
                String^ wanted = Convert::ToString(value, CultureInfo::InvariantCulture);
                for (int k = 0; k < box->Items->Count; ++k)
                    if (String::Equals(Convert::ToString(box->Items[k]), wanted, StringComparison::OrdinalIgnoreCase)) found = k;
            }
            else if (box->Items->Count > 0) found = 0;
            box->SelectedIndex = found;
            input = box;
        }
        else if (kind == "bool") {
            ComboBox^ box = gcnew ComboBox(); box->DropDownStyle = ComboBoxStyle::DropDownList;
            box->Items->Add("Yes (1)"); box->Items->Add("No (0)");
            int index = (field->Name == "is_current") ? 1 : 0;
            if (hasValue) {
                String^ s = Convert::ToString(value, CultureInfo::InvariantCulture)->Trim();
                bool on = (s == "1" || s->Equals("True", StringComparison::OrdinalIgnoreCase) || s->Equals("Yes", StringComparison::OrdinalIgnoreCase));
                index = on ? 0 : 1;
            }
            box->SelectedIndex = index;
            input = box;
        }
        else if (kind == "date") {
            DateTimePicker^ picker = gcnew DateTimePicker();
            picker->Format = DateTimePickerFormat::Custom; picker->CustomFormat = "yyyy-MM-dd";
            picker->Width = 200;
            if (field->Nullable) picker->ShowCheckBox = true;
            if (hasValue) {
                try { picker->Value = Convert::ToDateTime(value); } catch (Exception^) { }
                if (field->Nullable) picker->Checked = true;
            }
            else if (field->Nullable) picker->Checked = false;
            input = picker;
        }

        if (input == nullptr) {
            TextBox^ box = gcnew TextBox();
            if (hasValue) box->Text = Convert::ToString(value, CultureInfo::InvariantCulture);
            if (lockedKey) { box->ReadOnly = true; box->BackColor = Canvas(); }
            input = box;
        }
        input->Anchor = AnchorStyles::Left | AnchorStyles::Right;
        input->Margin = Pad(0, 4, 0, 0);
        if (dynamic_cast<DateTimePicker^>(input) != nullptr) input->Anchor = AnchorStyles::Left;

        Label^ label = gcnew Label();
        label->Text = field->Nullable ? field->Label : field->Label + " *";
        label->Font = Fnt(9.0f, true); label->AutoSize = true; label->Margin = Pad(0, 9, 8, 0);
        Label^ hint = gcnew Label();
        hint->Text = field->Hint; hint->ForeColor = Muted(); hint->Font = Fnt(8.0f, false);
        hint->AutoSize = false; hint->AutoEllipsis = true; hint->Dock = DockStyle::Fill; hint->Height = 22; hint->Margin = Pad(0, 0, 0, 6);

        grid->Controls->Add(label, 0, i * 2);
        grid->Controls->Add(input, 1, i * 2);
        grid->Controls->Add(hint, 1, i * 2 + 1);
        _inputs->Add(input);
    }
    host->Controls->Add(grid);
    layout->Controls->Add(host, 0, 1);

    Panel^ footer = gcnew Panel(); footer->Dock = DockStyle::Fill; footer->BackColor = Canvas();
    FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
    buttons->Dock = DockStyle::Right; buttons->Width = 300;
    buttons->FlowDirection = FlowDirection::RightToLeft; buttons->WrapContents = false;
    buttons->Padding = Pad(4, 12, 14, 4);
    Button^ cancel = gcnew Button(); cancel->Text = "Cancel"; cancel->Width = 100;
    StyleButton(cancel, 0); cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
    _save = gcnew Button(); _save->Text = "Save record"; _save->Width = 140;
    StyleButton(_save, 1); _save->Click += gcnew EventHandler(this, &RecordEditorForm::SaveClicked);
    buttons->Controls->Add(cancel); buttons->Controls->Add(_save);
    footer->Controls->Add(buttons);
    layout->Controls->Add(footer, 0, 2);
    Controls->Add(layout);
    CancelButton = cancel; AcceptButton = _save;
}

String^ RecordEditorForm::ReadField(int index) {
    FieldSpec^ field = _spec->Fields[index];
    Control^ control = _inputs[index];
    DateTimePicker^ picker = dynamic_cast<DateTimePicker^>(control);
    if (picker != nullptr) {
        if (picker->ShowCheckBox && !picker->Checked) return "";
        return picker->Value.ToString("yyyy-MM-dd", CultureInfo::InvariantCulture);
    }
    ComboBox^ box = dynamic_cast<ComboBox^>(control);
    if (box != nullptr) {
        if (field->Kind == "bool") return box->SelectedIndex == 1 ? "0" : "1";
        if (field->Kind == "lookup") {
            DataRowView^ row = dynamic_cast<DataRowView^>(box->SelectedItem);
            if (row == nullptr) {
                if (box->Tag == nullptr) return "";
                return Convert::ToString(box->Tag, CultureInfo::InvariantCulture);
            }
            Object^ id = row["id"];
            if (Convert::IsDBNull(id)) return "";
            return Convert::ToString(id, CultureInfo::InvariantCulture);
        }
        if (box->SelectedItem == nullptr) return "";
        return Convert::ToString(box->SelectedItem);
    }
    TextBox^ text = dynamic_cast<TextBox^>(control);
    if (text == nullptr) return "";
    return text->Text->Trim();
}

void RecordEditorForm::SaveClicked(Object^ sender, EventArgs^ e) {
    for (int i = 0; i < _inputs->Count; ++i) {
        FieldSpec^ field = _spec->Fields[i];
        String^ text = ReadField(i);
        String^ problem = nullptr;
        if (text->Length == 0) {
            if (!field->Nullable) problem = field->Label + " is required.";
        }
        else if (field->Kind == "int") {
            Int64 number;
            if (!Int64::TryParse(text, NumberStyles::Integer, CultureInfo::InvariantCulture, number)) problem = field->Label + " must be a whole number.";
        }
        else if (field->Kind == "decimal") {
            Decimal number;
            if (!Decimal::TryParse(text, NumberStyles::Number, CultureInfo::InvariantCulture, number)) problem = field->Label + " must be a number (use a dot for decimals).";
        }
        if (problem != nullptr) {
            MessageBox::Show(this, problem, "Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            _inputs[i]->Focus();
            return;
        }
    }
    this->DialogResult = System::Windows::Forms::DialogResult::OK;
    Close();
}

array<Object^>^ RecordEditorForm::Values::get() {
    array<Object^>^ values = gcnew array<Object^>(_inputs->Count);
    for (int i = 0; i < _inputs->Count; ++i) {
        String^ text = ReadField(i);
        if (_spec->Fields[i]->Nullable && text->Length == 0) values[i] = DBNull::Value;
        else values[i] = text;
    }
    return values;
}

// ---------------------------------------------------------------------------------------------
// LoginCreationForm
// ---------------------------------------------------------------------------------------------
LoginCreationForm::LoginCreationForm() {
    Text = "Create login"; StartPosition = FormStartPosition::CenterParent;
    AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog; MaximizeBox = false; MinimizeBox = false;
    ClientSize = Sz(540, 400); BackColor = Color::White; Font = Fnt(9.5f, false);

    Label^ title = gcnew Label(); title->Text = "Create a user account"; title->Font = Fnt(16.0f, true); title->ForeColor = Ink();
    title->Location = Point(25, 20); title->AutoSize = true; Controls->Add(title);

    Label^ l1 = gcnew Label(); l1->Text = "Person (without a login)"; l1->Location = Point(28, 82); l1->AutoSize = true; Controls->Add(l1);
    _personId = gcnew ComboBox(); _personId->DropDownStyle = ComboBoxStyle::DropDownList;
    _personId->Location = Point(210, 78); _personId->Width = 290; Controls->Add(_personId);
    DataTable^ people = AdminCrudService::LoadLookup(
        "SELECT p.person_id AS id, CONCAT(CAST(p.person_id AS CHAR), ' - ', p.first_name, ' ', p.last_name) AS label FROM persons p "
        "WHERE p.person_id NOT IN (SELECT person_id FROM users) AND (p.person_id IN (SELECT person_id FROM students) "
        "OR p.person_id IN (SELECT person_id FROM faculty) OR p.person_id IN (SELECT person_id FROM admin_staff)) "
        "ORDER BY p.person_id DESC LIMIT 5000");
    _personId->DataSource = people; _personId->DisplayMember = "label"; _personId->ValueMember = "id";

    Label^ l2 = gcnew Label(); l2->Text = "Username"; l2->Location = Point(28, 128); l2->AutoSize = true; Controls->Add(l2);
    _username = gcnew TextBox(); _username->Location = Point(210, 124); _username->Width = 290; Controls->Add(_username);
    Label^ l3 = gcnew Label(); l3->Text = "Role"; l3->Location = Point(28, 174); l3->AutoSize = true; Controls->Add(l3);
    _role = gcnew ComboBox(); _role->DropDownStyle = ComboBoxStyle::DropDownList;
    _role->Items->AddRange(gcnew array<Object^>{ "Student", "Faculty", "Admin" });
    _role->SelectedIndex = 0; _role->Location = Point(210, 170); _role->Width = 290; Controls->Add(_role);
    Label^ l4 = gcnew Label(); l4->Text = "Temporary password"; l4->Location = Point(28, 220); l4->AutoSize = true; Controls->Add(l4);
    _password = gcnew TextBox(); _password->Location = Point(210, 216); _password->Width = 290; _password->UseSystemPasswordChar = true; Controls->Add(_password);
    Label^ hint = gcnew Label();
    hint->Text = "Only people who already have a Student, Faculty or Admin Staff record and no login are listed. The role must match that record. Password: at least 10 characters.";
    hint->Location = Point(28, 262); hint->Size = Sz(480, 52); hint->ForeColor = Muted(); Controls->Add(hint);
    Button^ cancel = gcnew Button(); cancel->Text = "Cancel"; cancel->Location = Point(290, 338); StyleButton(cancel, 0);
    cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel; Controls->Add(cancel);
    Button^ save = gcnew Button(); save->Text = "Create login"; save->Location = Point(390, 338); StyleButton(save, 1);
    save->Click += gcnew EventHandler(this, &LoginCreationForm::SaveClicked); Controls->Add(save);
    CancelButton = cancel; AcceptButton = save;
}

void LoginCreationForm::SaveClicked(Object^ sender, EventArgs^ e) {
    if (_personId->SelectedItem == nullptr) {
        MessageBox::Show(this, "Select a person. Create the Person and role record first if the list is empty.", "Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(_username->Text) || _password->Text->Length < 10) {
        MessageBox::Show(this, "Enter a username and a password with at least 10 characters.", "Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    this->DialogResult = System::Windows::Forms::DialogResult::OK;
    Close();
}
Int64 LoginCreationForm::PersonId::get() {
    DataRowView^ row = dynamic_cast<DataRowView^>(_personId->SelectedItem);
    return Convert::ToInt64(row["id"]);
}
String^ LoginCreationForm::Username::get() { return _username->Text->Trim(); }
String^ LoginCreationForm::Password::get() { return _password->Text; }
String^ LoginCreationForm::Role::get() { return Convert::ToString(_role->SelectedItem); }

// ---------------------------------------------------------------------------------------------
// DashboardForm: shared helpers
// ---------------------------------------------------------------------------------------------
DataGridView^ DashboardForm::MakeGrid() {
    DataGridView^ grid = gcnew DataGridView();
    grid->Dock = DockStyle::Fill; grid->ReadOnly = true; grid->AllowUserToAddRows = false;
    grid->AllowUserToDeleteRows = false; grid->AllowUserToResizeRows = false;
    grid->MultiSelect = false; grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->AutoGenerateColumns = true; grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
    grid->BackgroundColor = Color::White; grid->BorderStyle = BorderStyle::None;
    grid->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
    grid->GridColor = Hairline();
    grid->ScrollBars = ScrollBars::Both;
    grid->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::AutoSize;
    grid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
    grid->ColumnHeadersDefaultCellStyle->WrapMode = DataGridViewTriState::True;
    grid->RowHeadersVisible = false; grid->EnableHeadersVisualStyles = false;
    grid->DefaultCellStyle->WrapMode = DataGridViewTriState::False;
    grid->RowTemplate->Height = 30;
    grid->MinimumSize = Sz(0, 80);
    grid->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(248, 250, 252);
    grid->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(248, 250, 252);
    grid->ColumnHeadersDefaultCellStyle->ForeColor = Color::FromArgb(51, 65, 85);
    grid->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::FromArgb(51, 65, 85);
    grid->ColumnHeadersDefaultCellStyle->Font = Fnt(8.5f, true);
    grid->ColumnHeadersDefaultCellStyle->Padding = Pad(8, 6, 8, 6);
    grid->DefaultCellStyle->Font = Fnt(9.0f, false);
    grid->DefaultCellStyle->Padding = Pad(8, 2, 8, 2);
    grid->DefaultCellStyle->ForeColor = Ink();
    grid->DefaultCellStyle->SelectionBackColor = Color::FromArgb(224, 231, 255);
    grid->DefaultCellStyle->SelectionForeColor = Ink();
    grid->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(250, 251, 253);
    grid->DataBindingComplete += gcnew DataGridViewBindingCompleteEventHandler(this, &DashboardForm::GridBound);
    return grid;
}

void DashboardForm::GridBound(Object^ sender, DataGridViewBindingCompleteEventArgs^ e) {
    DataGridView^ grid = dynamic_cast<DataGridView^>(sender);
    if (grid == nullptr) return;
    for each (DataGridViewColumn ^ column in grid->Columns) {
        column->HeaderText = PrettyHeader(column->Name);
        column->MinimumWidth = 70;
    }
}

Button^ DashboardForm::MakeButton(String^ text, EventHandler^ handler, int kind) {
    Button^ button = gcnew Button(); button->Text = text; StyleButton(button, kind);
    if (handler != nullptr) button->Click += handler;
    return button;
}

Label^ DashboardForm::MakeCaption(String^ text) {
    Label^ caption = gcnew Label();
    caption->Text = text; caption->Dock = DockStyle::Fill; caption->Font = Fnt(9.5f, true); caption->ForeColor = Ink();
    caption->TextAlign = ContentAlignment::MiddleLeft; caption->Padding = Pad(10, 0, 0, 0);
    return caption;
}

Panel^ DashboardForm::MakeMetricCard(String^ heading, String^ value, String^ caption, Color accent) {
    Panel^ card = gcnew Panel();
    card->Size = Sz(236, 100);
    card->BackColor = Color::White;
    card->Margin = Pad(0, 0, 16, 14);

    Panel^ strip = gcnew Panel(); strip->Dock = DockStyle::Left; strip->Width = 5; strip->BackColor = accent;
    card->Controls->Add(strip);

    Label^ name = gcnew Label(); name->Text = heading->ToUpperInvariant(); name->ForeColor = Muted();
    name->Font = Fnt(8.0f, true); name->Location = Point(18, 12); name->AutoSize = true;
    card->Controls->Add(name);

    Label^ number = gcnew Label(); number->Text = value; number->ForeColor = Ink();
    number->Font = Fnt(21.0f, true); number->Location = Point(16, 28); number->AutoSize = true;
    card->Controls->Add(number);

    Label^ detail = gcnew Label(); detail->Text = caption; detail->ForeColor = Muted(); detail->Font = Fnt(8.0f, false);
    detail->Location = Point(18, 74); detail->Size = Sz(200, 20); detail->AutoEllipsis = true; detail->AutoSize = false;
    detail->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
    card->Controls->Add(detail);
    return card;
}

void DashboardForm::FadeTick(Object^ sender, EventArgs^ e) {
    double next = Opacity + 0.12;
    if (next >= 1.0) { Opacity = 1.0; _fadeTimer->Stop(); }
    else Opacity = next;
}

void DashboardForm::ShowError(Exception^ ex) {
    MessageBox::Show(this, FriendlyMessage(ex), "UARMS - Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    _statusLabel->Text = "The last operation did not complete.";
}

// Rebuilds the KPI strip shown above the Faculty and Student workspaces.
void DashboardForm::RefreshSummary() {
    if (_summaryPanel == nullptr || _session == nullptr) return;
    try {
        List<Panel^>^ cards = gcnew List<Panel^>();
        if (_session->Role == "Student") {
            DataTable^ t = AcademicService::GetStudentSummary(_session->PersonId);
            if (t->Rows->Count > 0) {
                DataRow^ r = t->Rows[0];
                String^ required = r->IsNull("required_credits") ? Dash() : Convert::ToString(r["required_credits"]);
                String^ earned = r->IsNull("earned_credits") ? "0" : Convert::ToString(r["earned_credits"]);
                cards->Add(MakeMetricCard("Cumulative GPA", Gpa(r["cgpa"]), "Credit-weighted, 4.00 scale", Accent()));
                cards->Add(MakeMetricCard("Credits earned", earned, "of " + required + " required", Color::FromArgb(13, 148, 136)));
                cards->Add(MakeMetricCard("Current courses", Convert::ToString(r["current_courses"]), "Registered this semester", Color::FromArgb(217, 119, 6)));
                cards->Add(MakeMetricCard("Fee balance", Money(r["fee_balance"]), "Outstanding amount", Color::FromArgb(225, 29, 72)));
            }
        }
        else if (_session->Role == "Faculty") {
            DataTable^ t = AcademicService::GetFacultySummary(_session->PersonId);
            if (t->Rows->Count > 0) {
                DataRow^ r = t->Rows[0];
                cards->Add(MakeMetricCard("Assigned sections", Convert::ToString(r["sections"]), "Active course sections", Accent()));
                cards->Add(MakeMetricCard("Students taught", Convert::ToString(r["students"]), "Across your sections", Color::FromArgb(13, 148, 136)));
                cards->Add(MakeMetricCard("Grades pending", Convert::ToString(r["pending_grades"]), "Enrolled, not yet graded", Color::FromArgb(217, 119, 6)));
            }
        }
        _summaryPanel->SuspendLayout();
        while (_summaryPanel->Controls->Count > 0) {
            Control^ old = _summaryPanel->Controls[0];
            _summaryPanel->Controls->RemoveAt(0);
            delete old;
        }
        for each (Panel ^ card in cards) _summaryPanel->Controls->Add(card);
        _summaryPanel->ResumeLayout();
    }
    catch (Exception^) {
        // The KPI strip is informational; the main grids report database problems themselves.
    }
}

// ---------------------------------------------------------------------------------------------
// DashboardForm: shell
// ---------------------------------------------------------------------------------------------
DashboardForm::DashboardForm(UserSession^ session) {
    _session = session;
    Opacity = 0.0;
    Text = "UARMS | " + session->Role + " workspace";
    StartPosition = FormStartPosition::CenterScreen;
    WindowState = FormWindowState::Maximized;
    MinimumSize = Sz(920, 640);
    AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
    BackColor = Canvas();
    Font = Fnt(9.5f, false);

    TableLayoutPanel^ shell = gcnew TableLayoutPanel();
    shell->Dock = DockStyle::Fill; shell->ColumnCount = 1; shell->RowCount = 3;
    shell->Margin = Pad(0); shell->Padding = Pad(0);
    shell->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    shell->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 68.0f));
    shell->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    shell->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 28.0f));

    TableLayoutPanel^ header = gcnew TableLayoutPanel();
    header->Dock = DockStyle::Fill; header->BackColor = Ink();
    header->ColumnCount = 3; header->RowCount = 1; header->Margin = Pad(0); header->Padding = Pad(0);
    header->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 170.0f));
    header->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    header->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 150.0f));
    header->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

    Label^ brand = gcnew Label(); brand->Text = "UARMS"; brand->ForeColor = Color::White; brand->Font = Fnt(19.0f, true);
    brand->Dock = DockStyle::Fill; brand->TextAlign = ContentAlignment::MiddleLeft; brand->Padding = Pad(22, 0, 0, 0);
    header->Controls->Add(brand, 0, 0);

    Label^ identity = gcnew Label();
    identity->Text = session->FullName + "   " + Bullet() + "   " + session->Profile->GetRoleDescription() + "   " + Bullet() + "   " + session->Username;
    identity->ForeColor = Color::FromArgb(203, 213, 225); identity->Font = Fnt(9.5f, false);
    identity->Dock = DockStyle::Fill; identity->TextAlign = ContentAlignment::MiddleLeft; identity->AutoEllipsis = true;
    identity->Padding = Pad(8, 0, 8, 0);
    header->Controls->Add(identity, 1, 0);

    Panel^ actionsPanel = gcnew Panel(); actionsPanel->Dock = DockStyle::Fill; actionsPanel->BackColor = Ink();
    Button^ logout = gcnew Button(); logout->Text = "Logout"; StyleButton(logout, 0);
    logout->AutoSize = false; logout->Dock = DockStyle::Fill; logout->Margin = Pad(14, 16, 14, 16);
    logout->Click += gcnew EventHandler(this, &DashboardForm::Logout);
    actionsPanel->Padding = Pad(14, 15, 18, 15);
    actionsPanel->Controls->Add(logout);
    header->Controls->Add(actionsPanel, 2, 0);

    _tabs = gcnew TabControl();
    _tabs->Dock = DockStyle::Fill; _tabs->Margin = Pad(0); _tabs->Padding = Point(12, 6);
    _tabs->Appearance = TabAppearance::Normal; _tabs->SizeMode = TabSizeMode::Fixed; _tabs->Multiline = false;
    _tabs->Font = Fnt(9.5f, true);

    _statusLabel = gcnew Label(); _statusLabel->Dock = DockStyle::Fill; _statusLabel->Text = "Signed in as " + session->Username;
    _statusLabel->ForeColor = Muted(); _statusLabel->BackColor = Color::White;
    _statusLabel->Padding = Pad(14, 0, 0, 0); _statusLabel->TextAlign = ContentAlignment::MiddleLeft;
    _statusLabel->Font = Fnt(8.5f, false);

    shell->Controls->Add(header, 0, 0);
    shell->Controls->Add(_statusLabel, 0, 2);

    if (session->Role == "Admin") {
        TableLayoutPanel^ workspace = gcnew TableLayoutPanel();
        workspace->Dock = DockStyle::Fill; workspace->ColumnCount = 2; workspace->RowCount = 1;
        workspace->Margin = Pad(0); workspace->Padding = Pad(0);
        workspace->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 250.0f));
        workspace->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
        workspace->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
        _adminSidebar = gcnew Panel(); _adminSidebar->Dock = DockStyle::Fill; _adminSidebar->BackColor = Ink(); _adminSidebar->Margin = Pad(0);
        _tabs->ItemSize = Sz(170, 38);
        workspace->Controls->Add(_adminSidebar, 0, 0);
        workspace->Controls->Add(_tabs, 1, 0);
        shell->Controls->Add(workspace, 0, 1);
        Controls->Add(shell);
        InitializeAdminTabs();
        InitializeAdminSidebar();
    }
    else {
        _tabs->ItemSize = Sz(185, 40); _tabs->HotTrack = true;
        _tabs->Margin = Pad(14, 0, 14, 10);
        TableLayoutPanel^ content = gcnew TableLayoutPanel();
        content->Dock = DockStyle::Fill; content->ColumnCount = 1; content->RowCount = 2;
        content->Margin = Pad(0); content->Padding = Pad(0);
        content->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
        content->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 126.0f));
        content->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
        _summaryPanel = gcnew FlowLayoutPanel();
        _summaryPanel->Dock = DockStyle::Fill; _summaryPanel->WrapContents = true; _summaryPanel->AutoScroll = true;
        _summaryPanel->Padding = Pad(14, 14, 8, 0); _summaryPanel->BackColor = Canvas();
        content->Controls->Add(_summaryPanel, 0, 0);
        content->Controls->Add(_tabs, 0, 1);
        shell->Controls->Add(content, 0, 1);
        Controls->Add(shell);
        if (session->Role == "Faculty") InitializeFacultyTabs();
        else if (session->Role == "Student") InitializeStudentTabs();
        else throw gcnew InvalidOperationException("This user role is not supported.");
        RefreshSummary();
    }

    _fadeTimer = gcnew System::Windows::Forms::Timer();
    _fadeTimer->Interval = 15;
    _fadeTimer->Tick += gcnew EventHandler(this, &DashboardForm::FadeTick);
    _fadeTimer->Start();
}

void DashboardForm::Logout(Object^ sender, EventArgs^ e) {
    if (MessageBox::Show(this, "Are you sure you want to sign out?", "UARMS - Sign out",
        MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    AuditService::Log(_session->UserId, "LOGOUT", "users", _session->UserId.ToString(), "Signed out");
    _session = nullptr;
    Close(); // LoginForm::LoginClicked resumes and shows the login screen again.
}

// ---------------------------------------------------------------------------------------------
// Admin sidebar + navigation
// ---------------------------------------------------------------------------------------------
void DashboardForm::AddAdminNavHeading(FlowLayoutPanel^ parent, String^ heading) {
    Label^ label = gcnew Label();
    label->Text = heading; label->Width = 205; label->Height = 25; label->Margin = Pad(4, 12, 0, 0);
    label->ForeColor = Color::FromArgb(100, 116, 139); label->Font = Fnt(7.8f, true); label->TextAlign = ContentAlignment::MiddleLeft;
    parent->Controls->Add(label);
}

void DashboardForm::AddAdminNavItem(FlowLayoutPanel^ parent, String^ label, String^ target) {
    Button^ button = gcnew Button();
    button->Text = label; button->Tag = target; button->Width = 205; button->Height = 38;
    button->Margin = Pad(2, 1, 2, 1);
    button->FlatStyle = FlatStyle::Flat; button->FlatAppearance->BorderSize = 0;
    button->FlatAppearance->MouseOverBackColor = InkSoft();
    button->BackColor = Ink(); button->ForeColor = Color::FromArgb(203, 213, 225);
    button->Font = Fnt(9.2f, false); button->TextAlign = ContentAlignment::MiddleLeft;
    button->Cursor = Cursors::Hand;
    button->Padding = Pad(14, 0, 4, 0); button->UseVisualStyleBackColor = false;
    button->Click += gcnew EventHandler(this, &DashboardForm::AdminNavigationClicked);
    parent->Controls->Add(button);
    _adminNavButtons->Add(button);
}

void DashboardForm::InitializeAdminSidebar() {
    _adminNavButtons = gcnew List<Button^>();
    TableLayoutPanel^ sidebarLayout = gcnew TableLayoutPanel();
    sidebarLayout->Dock = DockStyle::Fill; sidebarLayout->ColumnCount = 1; sidebarLayout->RowCount = 2;
    sidebarLayout->Margin = Pad(0); sidebarLayout->Padding = Pad(0);
    sidebarLayout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    sidebarLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    sidebarLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 66.0f));

    FlowLayoutPanel^ menu = gcnew FlowLayoutPanel();
    menu->Dock = DockStyle::Fill; menu->FlowDirection = FlowDirection::TopDown; menu->WrapContents = false;
    menu->AutoScroll = true; menu->BackColor = Ink(); menu->Padding = Pad(12, 8, 8, 10); menu->Margin = Pad(0);

    AddAdminNavHeading(menu, "WORKSPACE");
    AddAdminNavItem(menu, "Overview", "overview");
    AddAdminNavHeading(menu, "PEOPLE & ACCESS");
    AddAdminNavItem(menu, "Persons", "entity:Persons");
    AddAdminNavItem(menu, "Students", "entity:Students");
    AddAdminNavItem(menu, "Faculty", "entity:Faculty");
    AddAdminNavItem(menu, "Admin staff", "entity:Admin Staff");
    AddAdminNavItem(menu, "User accounts", "entity:Users");
    AddAdminNavHeading(menu, "ACADEMIC SETUP");
    AddAdminNavItem(menu, "Departments", "entity:Departments");
    AddAdminNavItem(menu, "Programmes", "entity:Programmes");
    AddAdminNavItem(menu, "Courses", "entity:Courses");
    AddAdminNavItem(menu, "Course sections", "entity:Course Sections");
    AddAdminNavItem(menu, "Semesters", "entity:Semesters");
    AddAdminNavHeading(menu, "RECORDS & FINANCE");
    AddAdminNavItem(menu, "Enrollments", "entity:Enrollments");
    AddAdminNavItem(menu, "Grades", "entity:Grades");
    AddAdminNavItem(menu, "Fees", "entity:Fees");
    AddAdminNavItem(menu, "Graduation classes", "entity:Graduation Classes");
    AddAdminNavHeading(menu, "REPORTS");
    AddAdminNavItem(menu, "Graduation list", "report:Graduating students");
    AddAdminNavItem(menu, "Student transcript", "report:Student transcript");
    AddAdminNavItem(menu, "Outstanding fees", "report:Outstanding fees");
    AddAdminNavItem(menu, "Section enrolment", "report:Section enrollment summary");
    AddAdminNavItem(menu, "Audit log", "report:Audit log");

    Panel^ profilePanel = gcnew Panel(); profilePanel->Dock = DockStyle::Fill; profilePanel->BackColor = InkSoft();
    Label^ profileName = gcnew Label(); profileName->Text = _session->FullName; profileName->ForeColor = Color::White;
    profileName->Font = Fnt(9.0f, true); profileName->Location = Point(16, 12); profileName->Width = 215; profileName->AutoEllipsis = true;
    profilePanel->Controls->Add(profileName);
    String^ jobTitle = "ADMINISTRATOR";
    AdminStaff^ staff = dynamic_cast<AdminStaff^>(_session->Profile);
    if (staff != nullptr && !String::IsNullOrWhiteSpace(staff->JobTitle)) jobTitle = staff->JobTitle->ToUpperInvariant();
    Label^ profileRole = gcnew Label(); profileRole->Text = jobTitle; profileRole->ForeColor = Color::FromArgb(148, 163, 184);
    profileRole->Font = Fnt(7.0f, true); profileRole->Location = Point(17, 36); profileRole->Width = 215; profileRole->AutoEllipsis = true;
    profilePanel->Controls->Add(profileRole);

    sidebarLayout->Controls->Add(menu, 0, 0);
    sidebarLayout->Controls->Add(profilePanel, 0, 1);
    _adminSidebar->Controls->Add(sidebarLayout);

    if (_adminNavButtons->Count > 1) AdminNavigationClicked(_adminNavButtons[1], EventArgs::Empty);
}

void DashboardForm::AdminNavigationClicked(Object^ sender, EventArgs^ e) {
    Button^ clicked = dynamic_cast<Button^>(sender);
    if (clicked == nullptr || clicked->Tag == nullptr) return;
    String^ target = Convert::ToString(clicked->Tag);
    for each (Button ^ item in _adminNavButtons) {
        bool selected = String::Equals(Convert::ToString(item->Tag), target, StringComparison::OrdinalIgnoreCase);
        item->BackColor = selected ? Accent() : Ink();
        item->ForeColor = selected ? Color::White : Color::FromArgb(203, 213, 225);
        item->Font = Fnt(9.2f, selected);
    }
    try {
        if (target == "overview") {
            _tabs->SelectedIndex = 0;
            _statusLabel->Text = "Overview loaded.";
            return;
        }
        if (target->StartsWith("entity:", StringComparison::Ordinal)) {
            String^ entity = target->Substring(7);
            _tabs->SelectedIndex = 1;
            int itemIndex = _entityPicker->FindStringExact(entity);
            if (itemIndex >= 0 && _entityPicker->SelectedIndex != itemIndex) _entityPicker->SelectedIndex = itemIndex;
            else LoadAdminGrid();
            return;
        }
        if (target->StartsWith("report:", StringComparison::Ordinal)) {
            String^ report = target->Substring(7);
            _tabs->SelectedIndex = 2;
            int reportIndex = _reportPicker->FindStringExact(report);
            if (reportIndex >= 0) _reportPicker->SelectedIndex = reportIndex;
            if (report == "Student transcript") { _statusLabel->Text = "Enter a student number, then run the report."; _reportStudentNumber->Focus(); }
            else { _statusLabel->Text = "Running " + report + "..."; RunReport(nullptr, EventArgs::Empty); }
            return;
        }
    }
    catch (Exception^ ex) { ShowError(ex); }
}

// ---------------------------------------------------------------------------------------------
// Admin: Overview
// ---------------------------------------------------------------------------------------------
void DashboardForm::InitializeAdminOverview() {
    _adminOverviewPage = gcnew TabPage("Overview");
    _adminOverviewPage->BackColor = Canvas();

    Panel^ body = gcnew Panel();
    body->Dock = DockStyle::Fill; body->BackColor = Canvas(); body->AutoScroll = true;
    body->Padding = Pad(28, 22, 24, 18);

    // Fixed row heights + percentage columns: deterministic, responsive, and nothing can overlap.
    TableLayoutPanel^ stack = gcnew TableLayoutPanel();
    stack->Dock = DockStyle::Top; stack->Height = 500; stack->ColumnCount = 1; stack->RowCount = 7;
    stack->Margin = Pad(0); stack->Padding = Pad(0);
    stack->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    array<float>^ heights = gcnew array<float>{ 44.0f, 28.0f, 40.0f, 238.0f, 34.0f, 62.0f, 30.0f };
    for (int i = 0; i < heights->Length; ++i) stack->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, heights[i]));

    Label^ title = gcnew Label(); title->Text = "Overview"; title->Font = Fnt(22.0f, true); title->ForeColor = Ink(); title->AutoSize = true;
    stack->Controls->Add(title, 0, 0);
    Label^ subtitle = gcnew Label(); subtitle->Text = "A summary of the university's academic records and administration.";
    subtitle->Font = Fnt(9.5f, false); subtitle->ForeColor = Muted(); subtitle->AutoSize = true; subtitle->Margin = Pad(3, 3, 3, 0);
    stack->Controls->Add(subtitle, 0, 1);
    Label^ sectionTitle = gcnew Label(); sectionTitle->Text = "UNIVERSITY AT A GLANCE"; sectionTitle->Font = Fnt(8.0f, true);
    sectionTitle->ForeColor = Muted(); sectionTitle->AutoSize = true; sectionTitle->Margin = Pad(3, 16, 3, 0);
    stack->Controls->Add(sectionTitle, 0, 2);

    String^ students = Dash(); String^ faculty = Dash(); String^ courses = Dash();
    String^ programmes = Dash(); String^ openFees = Dash(); String^ enrolments = Dash();
    try {
        students = Convert::ToString(Database::Scalar("SELECT COUNT(*) FROM students WHERE status='Active'", nullptr));
        faculty = Convert::ToString(Database::Scalar("SELECT COUNT(*) FROM faculty WHERE status='Active'", nullptr));
        courses = Convert::ToString(Database::Scalar("SELECT COUNT(*) FROM courses WHERE is_active=1", nullptr));
        programmes = Convert::ToString(Database::Scalar("SELECT COUNT(*) FROM programmes WHERE is_active=1", nullptr));
        openFees = Money(Database::Scalar("SELECT COALESCE(SUM(amount-paid_amount),0) FROM fees WHERE status IN ('Pending','Partially Paid')", nullptr));
        enrolments = Convert::ToString(Database::Scalar("SELECT COUNT(*) FROM enrollments WHERE status='Enrolled'", nullptr));
    }
    catch (Exception^) { /* keep the page usable during a temporary database outage */ }

    TableLayoutPanel^ metrics = gcnew TableLayoutPanel();
    metrics->Dock = DockStyle::Fill; metrics->ColumnCount = 3; metrics->RowCount = 2; metrics->Margin = Pad(0); metrics->Padding = Pad(0);
    for (int c = 0; c < 3; ++c) metrics->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 33.33f));
    metrics->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 114.0f));
    metrics->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 114.0f));
    array<Panel^>^ cards = gcnew array<Panel^>{
        MakeMetricCard("Active students", students, "Currently active student records", Accent()),
        MakeMetricCard("Active faculty", faculty, "Currently active faculty records", Color::FromArgb(13, 148, 136)),
        MakeMetricCard("Active courses", courses, "Courses in the catalogue", Color::FromArgb(217, 119, 6)),
        MakeMetricCard("Programmes", programmes, "Active degree programmes", Color::FromArgb(2, 132, 199)),
        MakeMetricCard("Open fee balance", openFees, "Pending or partially paid", Color::FromArgb(225, 29, 72)),
        MakeMetricCard("Current enrolments", enrolments, "Students registered in sections", Color::FromArgb(22, 163, 74)) };
    for (int i = 0; i < cards->Length; ++i) {
        cards[i]->Dock = DockStyle::Fill;
        metrics->Controls->Add(cards[i], i % 3, i / 3);
    }
    stack->Controls->Add(metrics, 0, 3);

    Label^ quickTitle = gcnew Label(); quickTitle->Text = "QUICK ACTIONS"; quickTitle->Font = Fnt(8.0f, true);
    quickTitle->ForeColor = Muted(); quickTitle->AutoSize = true; quickTitle->Margin = Pad(3, 12, 3, 0);
    stack->Controls->Add(quickTitle, 0, 4);

    FlowLayoutPanel^ quick = gcnew FlowLayoutPanel();
    quick->Dock = DockStyle::Fill; quick->WrapContents = true; quick->Padding = Pad(0); quick->AutoScroll = true;
    Button^ a = MakeButton("Manage students", gcnew EventHandler(this, &DashboardForm::AdminNavigationClicked), 1); a->Tag = "entity:Students";
    Button^ b = MakeButton("Manage courses", gcnew EventHandler(this, &DashboardForm::AdminNavigationClicked), 0); b->Tag = "entity:Courses";
    Button^ c = MakeButton("Graduation list", gcnew EventHandler(this, &DashboardForm::AdminNavigationClicked), 0); c->Tag = "report:Graduating students";
    Button^ d = MakeButton("Audit log", gcnew EventHandler(this, &DashboardForm::AdminNavigationClicked), 0); d->Tag = "report:Audit log";
    array<Button^>^ quickButtons = gcnew array<Button^>{ a, b, c, d };
    for each (Button ^ qb in quickButtons) { qb->Margin = Pad(0, 4, 10, 4); quick->Controls->Add(qb); }
    stack->Controls->Add(quick, 0, 5);

    Label^ note = gcnew Label(); note->Text = "Use the navigation menu to manage people, academic setup, enrolments, grades, fees and reports.";
    note->ForeColor = Muted(); note->Font = Fnt(8.5f, false); note->AutoSize = true; note->Margin = Pad(3, 8, 3, 0);
    stack->Controls->Add(note, 0, 6);

    body->Controls->Add(stack);
    _adminOverviewPage->Controls->Add(body);
    _tabs->TabPages->Add(_adminOverviewPage);
}

// ---------------------------------------------------------------------------------------------
// Admin: record management
// ---------------------------------------------------------------------------------------------
void DashboardForm::InitializeAdminTabs() {
    InitializeAdminOverview();
    TabPage^ management = gcnew TabPage("Record management");
    management->BackColor = Canvas();

    Panel^ head = gcnew Panel(); head->Dock = DockStyle::Fill; head->BackColor = Canvas();
    _adminHeading = gcnew Label(); _adminHeading->Font = Fnt(18.0f, true); _adminHeading->ForeColor = Ink();
    _adminHeading->AutoSize = true; _adminHeading->Location = Point(14, 6); head->Controls->Add(_adminHeading);
    _adminSubheading = gcnew Label(); _adminSubheading->Font = Fnt(9.0f, false); _adminSubheading->ForeColor = Muted();
    _adminSubheading->AutoSize = true; _adminSubheading->Location = Point(17, 40); head->Controls->Add(_adminSubheading);

    FlowLayoutPanel^ filters = gcnew FlowLayoutPanel();
    filters->Dock = DockStyle::Fill; filters->WrapContents = true; filters->Padding = Pad(10, 6, 8, 0); filters->BackColor = Canvas();
    _entityPicker = gcnew ComboBox(); _entityPicker->DropDownStyle = ComboBoxStyle::DropDownList; _entityPicker->Width = 180;
    _entityPicker->Margin = Pad(3, 7, 8, 3);
    for each (EntitySpec ^ spec in AdminCrudService::GetSpecs()) _entityPicker->Items->Add(spec->Key);
    _entityPicker->SelectedIndex = 0;
    filters->Controls->Add(_entityPicker);
    _adminSearch = gcnew TextBox(); _adminSearch->Width = 240; _adminSearch->Margin = Pad(3, 7, 6, 3);
    _adminSearch->KeyPress += gcnew KeyPressEventHandler(this, &DashboardForm::AdminSearchKeyPress);
    filters->Controls->Add(_adminSearch);
    Button^ search = MakeButton("Search", gcnew EventHandler(this, &DashboardForm::AdminSearch), 0); search->Margin = Pad(3, 3, 3, 3);
    Button^ clear = MakeButton("Clear", gcnew EventHandler(this, &DashboardForm::AdminClearSearch), 0); clear->Margin = Pad(3, 3, 8, 3);
    filters->Controls->Add(search); filters->Controls->Add(clear);
    _adminCount = gcnew Label(); _adminCount->AutoSize = true; _adminCount->ForeColor = Muted(); _adminCount->Margin = Pad(6, 12, 3, 3);
    filters->Controls->Add(_adminCount);

    FlowLayoutPanel^ actions = gcnew FlowLayoutPanel();
    actions->Dock = DockStyle::Fill; actions->WrapContents = true; actions->Padding = Pad(10, 4, 8, 0); actions->BackColor = Canvas();
    Button^ add = MakeButton("Add", gcnew EventHandler(this, &DashboardForm::AdminAdd), 1);
    Button^ edit = MakeButton("Edit", gcnew EventHandler(this, &DashboardForm::AdminEdit), 0);
    Button^ deactivate = MakeButton("Deactivate / delete", gcnew EventHandler(this, &DashboardForm::AdminDeactivate), 2);
    Button^ refresh = MakeButton("Refresh", gcnew EventHandler(this, &DashboardForm::AdminRefresh), 0);
    Button^ export_ = MakeButton("Export CSV", gcnew EventHandler(this, &DashboardForm::AdminExport), 0);
    Button^ createLogin = MakeButton("Create login", gcnew EventHandler(this, &DashboardForm::AdminCreateLogin), 0);
    array<Button^>^ actionButtons = gcnew array<Button^>{ add, edit, deactivate, refresh, export_, createLogin };
    for each (Button ^ action in actionButtons) { action->Margin = Pad(3, 3, 5, 3); actions->Controls->Add(action); }

    _adminGrid = MakeGrid();
    _adminGrid->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &DashboardForm::AdminGridDoubleClick);

    TableLayoutPanel^ layout = gcnew TableLayoutPanel();
    layout->Dock = DockStyle::Fill; layout->ColumnCount = 1; layout->RowCount = 4; layout->Margin = Pad(0); layout->Padding = Pad(0);
    layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 68.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 56.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 56.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    layout->Controls->Add(head, 0, 0);
    layout->Controls->Add(filters, 0, 1);
    layout->Controls->Add(actions, 0, 2);
    layout->Controls->Add(_adminGrid, 0, 3);
    management->Controls->Add(layout);
    _entityPicker->SelectedIndexChanged += gcnew EventHandler(this, &DashboardForm::AdminEntityChanged);
    _tabs->TabPages->Add(management);
    InitializeAdminReports();
    try { LoadAdminGrid(); } catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::LoadAdminGrid() {
    if (_entityPicker == nullptr || _adminGrid == nullptr || _entityPicker->SelectedItem == nullptr) return;
    String^ entity = Convert::ToString(_entityPicker->SelectedItem);
    String^ term = _adminSearch->Text->Trim();
    _adminGrid->DataSource = AdminCrudService::Load(entity, term);
    Int64 total = AdminCrudService::Count(entity, term);
    _adminHeading->Text = entity;
    _adminSubheading->Text = EntityBlurb(entity);
    String^ counts = "Showing " + _adminGrid->Rows->Count.ToString() + " of " + total.ToString() + " records";
    if (total > AdminCrudService::MaxRows) counts += " (first " + Convert::ToString(AdminCrudService::MaxRows) + "; refine the search to narrow down)";
    _adminCount->Text = counts;
    _statusLabel->Text = "Loaded " + entity + " records.";
}

void DashboardForm::AdminEntityChanged(Object^ sender, EventArgs^ e) {
    _adminSearch->Clear();
    try { LoadAdminGrid(); } catch (Exception^ ex) { ShowError(ex); }
}
void DashboardForm::AdminRefresh(Object^ sender, EventArgs^ e) { try { LoadAdminGrid(); } catch (Exception^ ex) { ShowError(ex); } }
void DashboardForm::AdminSearch(Object^ sender, EventArgs^ e) { try { LoadAdminGrid(); } catch (Exception^ ex) { ShowError(ex); } }
void DashboardForm::AdminClearSearch(Object^ sender, EventArgs^ e) { _adminSearch->Clear(); try { LoadAdminGrid(); } catch (Exception^ ex) { ShowError(ex); } }
void DashboardForm::AdminSearchKeyPress(Object^ sender, KeyPressEventArgs^ e) {
    if (e->KeyChar == '\r') { e->Handled = true; AdminSearch(sender, EventArgs::Empty); }
}
void DashboardForm::AdminGridDoubleClick(Object^ sender, DataGridViewCellEventArgs^ e) {
    if (e->RowIndex >= 0) AdminEdit(sender, EventArgs::Empty);
}
void DashboardForm::AdminExport(Object^ sender, EventArgs^ e) {
    try { ExportGridToCsv(this, _adminGrid, Convert::ToString(_entityPicker->SelectedItem)->Replace(" ", "_")); }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::AdminAdd(Object^ sender, EventArgs^ e) {
    try {
        EntitySpec^ spec = AdminCrudService::GetSpec(Convert::ToString(_entityPicker->SelectedItem));
        if (spec->Key == "Users") {
            MessageBox::Show(this, "Use the Create login action so a secure password salt and hash are generated for every account.",
                "Create login", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        RecordEditorForm^ editor = gcnew RecordEditorForm(spec, nullptr);
        if (editor->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
            AdminCrudService::Save(spec->Key, editor->Values, Nullable<Int64>());
            AuditService::Log(_session->UserId, "CREATE", spec->TableName, nullptr, "Record created from the admin workspace");
            LoadAdminGrid();
        }
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::AdminEdit(Object^ sender, EventArgs^ e) {
    try {
        if (_adminGrid->CurrentRow == nullptr) throw gcnew InvalidOperationException("Select a record first.");
        EntitySpec^ spec = AdminCrudService::GetSpec(Convert::ToString(_entityPicker->SelectedItem));
        Int64 id = Convert::ToInt64(_adminGrid->CurrentRow->Cells[spec->PrimaryKey]->Value);
        RecordEditorForm^ editor = gcnew RecordEditorForm(spec, _adminGrid->CurrentRow);
        if (editor->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
            AdminCrudService::Save(spec->Key, editor->Values, Nullable<Int64>(id));
            AuditService::Log(_session->UserId, "UPDATE", spec->TableName, id.ToString(), "Record updated from the admin workspace");
            LoadAdminGrid();
        }
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::AdminDeactivate(Object^ sender, EventArgs^ e) {
    try {
        if (_adminGrid->CurrentRow == nullptr) throw gcnew InvalidOperationException("Select a record first.");
        EntitySpec^ spec = AdminCrudService::GetSpec(Convert::ToString(_entityPicker->SelectedItem));
        Int64 id = Convert::ToInt64(_adminGrid->CurrentRow->Cells[spec->PrimaryKey]->Value);
        String^ confirmation = "Apply the configured safe deactivation/delete action to " + spec->Key + " record " + id.ToString() + "?";
        if (spec->Key == "Persons")
            confirmation = "Deactivate this Person's linked Student/Faculty/Admin Staff records and disable the login? The Person identity and academic history will be retained.";
        if (MessageBox::Show(this, confirmation, "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes) return;
        AdminCrudService::Deactivate(spec->Key, id);
        AuditService::Log(_session->UserId, "DEACTIVATE", spec->TableName, id.ToString(), "Record deactivated or deleted from the admin workspace");
        LoadAdminGrid();
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::AdminCreateLogin(Object^ sender, EventArgs^ e) {
    try {
        LoginCreationForm^ form = gcnew LoginCreationForm();
        if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
            AdminCrudService::CreateLogin(form->PersonId, form->Username, form->Role, form->Password);
            AuditService::Log(_session->UserId, "CREATE_LOGIN", "users", form->PersonId.ToString(), "Login created for role " + form->Role);
            MessageBox::Show(this, "Login account created.", "UARMS", MessageBoxButtons::OK, MessageBoxIcon::Information);
            if (Convert::ToString(_entityPicker->SelectedItem) == "Users") LoadAdminGrid();
        }
    }
    catch (Exception^ ex) { ShowError(ex); }
}

// ---------------------------------------------------------------------------------------------
// Admin: reports
// ---------------------------------------------------------------------------------------------
void DashboardForm::InitializeAdminReports() {
    TabPage^ reports = gcnew TabPage("Academic reports");
    reports->BackColor = Canvas();

    FlowLayoutPanel^ toolbar = gcnew FlowLayoutPanel();
    toolbar->Dock = DockStyle::Fill; toolbar->WrapContents = true; toolbar->Padding = Pad(10, 10, 8, 0); toolbar->BackColor = Canvas();
    _reportPicker = gcnew ComboBox(); _reportPicker->DropDownStyle = ComboBoxStyle::DropDownList; _reportPicker->Width = 230;
    _reportPicker->Margin = Pad(3, 7, 8, 3);
    _reportPicker->Items->AddRange(gcnew array<Object^>{ "Graduating students", "Student transcript", "Outstanding fees", "Section enrollment summary", "Audit log" });
    _reportPicker->SelectedIndex = 0;
    _reportPicker->SelectedIndexChanged += gcnew EventHandler(this, &DashboardForm::ReportPickerChanged);
    toolbar->Controls->Add(_reportPicker);

    Label^ label = gcnew Label(); label->Text = "Student number:"; label->AutoSize = true; label->Margin = Pad(4, 11, 2, 3);
    toolbar->Controls->Add(label);
    _reportStudentNumber = gcnew TextBox(); _reportStudentNumber->Width = 170; _reportStudentNumber->Margin = Pad(3, 7, 8, 3);
    _reportStudentNumber->Enabled = false;
    toolbar->Controls->Add(_reportStudentNumber);

    Button^ run = MakeButton("Run report", gcnew EventHandler(this, &DashboardForm::RunReport), 1); run->Margin = Pad(3, 3, 5, 3);
    Button^ export_ = MakeButton("Export CSV", gcnew EventHandler(this, &DashboardForm::ExportReport), 0); export_->Margin = Pad(3, 3, 5, 3);
    toolbar->Controls->Add(run); toolbar->Controls->Add(export_);

    _reportGrid = MakeGrid();
    Label^ note = gcnew Label(); note->Dock = DockStyle::Fill;
    note->Text = "Graduation eligibility uses each programme's required credits and the graduation-classification table (CGPA bands).";
    note->ForeColor = Muted(); note->Padding = Pad(12, 0, 8, 0); note->AutoEllipsis = true; note->TextAlign = ContentAlignment::MiddleLeft;

    TableLayoutPanel^ layout = gcnew TableLayoutPanel();
    layout->Dock = DockStyle::Fill; layout->ColumnCount = 1; layout->RowCount = 3; layout->Margin = Pad(0); layout->Padding = Pad(0);
    layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 34.0f));
    layout->Controls->Add(toolbar, 0, 0);
    layout->Controls->Add(_reportGrid, 0, 1);
    layout->Controls->Add(note, 0, 2);
    reports->Controls->Add(layout);
    _tabs->TabPages->Add(reports);
}

void DashboardForm::ReportPickerChanged(Object^ sender, EventArgs^ e) {
    _reportStudentNumber->Enabled = (Convert::ToString(_reportPicker->SelectedItem) == "Student transcript");
}

void DashboardForm::RunReport(Object^ sender, EventArgs^ e) {
    try {
        String^ report = Convert::ToString(_reportPicker->SelectedItem);
        if (report == "Graduating students") _reportGrid->DataSource = ReportService::GetGraduationList();
        else if (report == "Outstanding fees") _reportGrid->DataSource = ReportService::GetOutstandingFees();
        else if (report == "Section enrollment summary") _reportGrid->DataSource = ReportService::GetSectionEnrollmentSummary();
        else if (report == "Audit log") _reportGrid->DataSource = ReportService::GetAuditLog();
        else {
            if (String::IsNullOrWhiteSpace(_reportStudentNumber->Text)) throw gcnew ArgumentException("Enter a student number for the transcript report.");
            DataTable^ table = ReportService::GetTranscriptByStudentNumber(_reportStudentNumber->Text);
            _reportGrid->DataSource = table;
            if (table->Rows->Count == 0) {
                _statusLabel->Text = "No academic records found for student number " + _reportStudentNumber->Text->Trim() + ".";
                return;
            }
            Decimal points = Decimal::Zero; Decimal credits = Decimal::Zero;
            for each (DataRow ^ row in table->Rows) {
                if (row->IsNull("grade_points") || row->IsNull("credits")) continue;
                Decimal c = Convert::ToDecimal(row["credits"]);
                points = Decimal::Add(points, Decimal::Multiply(c, Convert::ToDecimal(row["grade_points"])));
                credits = Decimal::Add(credits, c);
            }
            String^ cgpa = Dash();
            if (credits > Decimal::Zero) cgpa = Gpa(Decimal::Round(Decimal::Divide(points, credits), 2));
            _statusLabel->Text = "Transcript for " + Convert::ToString(table->Rows[0]["student_name"]) + ": CGPA " + cgpa +
                " over " + credits.ToString("0.#", CultureInfo::InvariantCulture) + " graded credits.";
            return;
        }
        _statusLabel->Text = report + ": " + _reportGrid->Rows->Count.ToString() + " rows.";
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::ExportReport(Object^ sender, EventArgs^ e) {
    try { ExportGridToCsv(this, _reportGrid, Convert::ToString(_reportPicker->SelectedItem)->Replace(" ", "_")); }
    catch (Exception^ ex) { ShowError(ex); }
}

// ---------------------------------------------------------------------------------------------
// Faculty workspace
// ---------------------------------------------------------------------------------------------
void DashboardForm::InitializeFacultyTabs() {
    TabPage^ page = gcnew TabPage("My teaching");
    page->BackColor = Canvas();

    TableLayoutPanel^ layout = gcnew TableLayoutPanel();
    layout->Dock = DockStyle::Fill; layout->ColumnCount = 1; layout->RowCount = 7; layout->Padding = Pad(6);
    layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 50.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 28.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 36.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 28.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 64.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 100.0f));
    layout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 26.0f));

    FlowLayoutPanel^ top = gcnew FlowLayoutPanel();
    top->Dock = DockStyle::Fill; top->WrapContents = true; top->Padding = Pad(4, 5, 4, 3);
    Button^ refresh = MakeButton("Refresh sections", gcnew EventHandler(this, &DashboardForm::FacultySectionChanged), 0);
    refresh->Margin = Pad(3);
    Button^ exportRoster = MakeButton("Export roster CSV", gcnew EventHandler(this, &DashboardForm::ExportRoster), 0);
    exportRoster->Margin = Pad(3);
    top->Controls->Add(refresh); top->Controls->Add(exportRoster);
    Label^ help = gcnew Label(); help->Text = "Select a section to load its students, then select a student to enter a grade.";
    help->AutoSize = true; help->ForeColor = Muted(); help->Margin = Pad(8, 10, 3, 3);
    top->Controls->Add(help);

    _sectionsGrid = MakeGrid(); _sectionsGrid->MinimumSize = Sz(0, 80);
    _sectionsGrid->SelectionChanged += gcnew EventHandler(this, &DashboardForm::FacultySectionChanged);
    _rosterGrid = MakeGrid(); _rosterGrid->MinimumSize = Sz(0, 90);

    TableLayoutPanel^ gradePanel = gcnew TableLayoutPanel();
    gradePanel->Dock = DockStyle::Fill; gradePanel->ColumnCount = 4; gradePanel->RowCount = 2; gradePanel->Padding = Pad(8, 6, 8, 6);
    gradePanel->BackColor = Color::White;
    gradePanel->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 110.0f));
    gradePanel->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 150.0f));
    gradePanel->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    gradePanel->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 140.0f));
    gradePanel->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 42.0f));
    gradePanel->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 58.0f));

    Label^ gl = gcnew Label(); gl->Text = "Letter grade"; gl->Dock = DockStyle::Fill; gl->TextAlign = ContentAlignment::BottomLeft;
    gradePanel->Controls->Add(gl, 0, 0);
    _gradeLetter = gcnew ComboBox(); _gradeLetter->DropDownStyle = ComboBoxStyle::DropDownList;
    _gradeLetter->Items->AddRange(gcnew array<Object^>{ "A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D+", "D", "F" });
    _gradeLetter->SelectedIndex = 0; _gradeLetter->Dock = DockStyle::Fill; _gradeLetter->Margin = Pad(3, 2, 8, 3);
    gradePanel->Controls->Add(_gradeLetter, 0, 1);
    Label^ sl = gcnew Label(); sl->Text = "Score (0-100)"; sl->Dock = DockStyle::Fill; sl->TextAlign = ContentAlignment::BottomLeft;
    gradePanel->Controls->Add(sl, 1, 0);
    _gradeScore = gcnew TextBox(); _gradeScore->Dock = DockStyle::Fill; _gradeScore->Margin = Pad(3, 2, 8, 3);
    gradePanel->Controls->Add(_gradeScore, 1, 1);
    Label^ fl = gcnew Label(); fl->Text = "Feedback (optional)"; fl->Dock = DockStyle::Fill; fl->TextAlign = ContentAlignment::BottomLeft;
    gradePanel->Controls->Add(fl, 2, 0);
    _gradeFeedback = gcnew TextBox(); _gradeFeedback->Dock = DockStyle::Fill; _gradeFeedback->Margin = Pad(3, 2, 8, 3);
    gradePanel->Controls->Add(_gradeFeedback, 2, 1);
    Button^ save = MakeButton("Save grade", gcnew EventHandler(this, &DashboardForm::SaveFacultyGrade), 1);
    save->AutoSize = false; save->Dock = DockStyle::Fill; save->Margin = Pad(4, 14, 4, 6);
    gradePanel->Controls->Add(save, 3, 0);
    gradePanel->SetRowSpan(save, 2);

    Label^ instruction = gcnew Label(); instruction->Text = "Grades are saved only for students enrolled in your assigned sections.";
    instruction->Dock = DockStyle::Fill; instruction->ForeColor = Muted(); instruction->TextAlign = ContentAlignment::MiddleLeft;
    instruction->Padding = Pad(8, 0, 0, 0);

    layout->Controls->Add(top, 0, 0);
    layout->Controls->Add(MakeCaption("Your course sections"), 0, 1);
    layout->Controls->Add(_sectionsGrid, 0, 2);
    layout->Controls->Add(MakeCaption("Class roster"), 0, 3);
    layout->Controls->Add(_rosterGrid, 0, 4);
    layout->Controls->Add(gradePanel, 0, 5);
    layout->Controls->Add(instruction, 0, 6);
    page->Controls->Add(layout);
    _tabs->TabPages->Add(page);
    try { LoadFacultySections(); } catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::LoadFacultySections() {
    _sectionsGrid->DataSource = AcademicService::GetFacultySections(_session->PersonId);
    if (_sectionsGrid->Rows->Count > 0) {
        _sectionsGrid->CurrentCell = _sectionsGrid->Rows[0]->Cells["section_id"];
        Int64 sectionId = Convert::ToInt64(_sectionsGrid->Rows[0]->Cells["section_id"]->Value);
        _rosterGrid->DataSource = AcademicService::GetFacultyRoster(_session->PersonId, sectionId);
    }
    else _rosterGrid->DataSource = nullptr;
    RefreshSummary();
}

void DashboardForm::FacultySectionChanged(Object^ sender, EventArgs^ e) {
    try {
        if (_session == nullptr) return;
        if (sender != _sectionsGrid) { LoadFacultySections(); return; }
        if (_sectionsGrid->CurrentRow == nullptr) return;
        Int64 sectionId = Convert::ToInt64(_sectionsGrid->CurrentRow->Cells["section_id"]->Value);
        _rosterGrid->DataSource = AcademicService::GetFacultyRoster(_session->PersonId, sectionId);
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::SaveFacultyGrade(Object^ sender, EventArgs^ e) {
    try {
        if (_rosterGrid->CurrentRow == nullptr) throw gcnew InvalidOperationException("Select a student from the roster.");
        Int64 enrollmentId = Convert::ToInt64(_rosterGrid->CurrentRow->Cells["enrollment_id"]->Value);
        Decimal score;
        if (!Decimal::TryParse(_gradeScore->Text->Trim(), NumberStyles::Number, CultureInfo::InvariantCulture, score))
            throw gcnew ArgumentException("Enter a numeric score between 0 and 100 (use a dot for decimals).");
        String^ letter = Convert::ToString(_gradeLetter->SelectedItem);
        AcademicService::SaveGrade(_session->PersonId, enrollmentId, letter, score, _gradeFeedback->Text);
        AuditService::Log(_session->UserId, "GRADE_SAVED", "grades", enrollmentId.ToString(), "Grade " + letter + " recorded");
        MessageBox::Show(this, "Grade saved.", "UARMS", MessageBoxButtons::OK, MessageBoxIcon::Information);
        _gradeScore->Clear(); _gradeFeedback->Clear();
        FacultySectionChanged(this, EventArgs::Empty);
        RefreshSummary();
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::ExportRoster(Object^ sender, EventArgs^ e) {
    try { ExportGridToCsv(this, _rosterGrid, "class_roster"); }
    catch (Exception^ ex) { ShowError(ex); }
}

// ---------------------------------------------------------------------------------------------
// Student workspace
// ---------------------------------------------------------------------------------------------
void DashboardForm::InitializeStudentTabs() {
    // ---- Course registration ----
    TabPage^ registration = gcnew TabPage("Course registration");
    registration->BackColor = Canvas();
    FlowLayoutPanel^ toolbar = gcnew FlowLayoutPanel();
    toolbar->Dock = DockStyle::Fill; toolbar->WrapContents = true; toolbar->Padding = Pad(8, 8, 8, 0);
    Button^ enroll = MakeButton("Register for selected course", gcnew EventHandler(this, &DashboardForm::EnrollStudent), 1);
    Button^ drop = MakeButton("Drop selected registration", gcnew EventHandler(this, &DashboardForm::DropCourse), 2);
    Button^ refresh = MakeButton("Refresh", gcnew EventHandler(this, &DashboardForm::RefreshStudentData), 0);
    enroll->Margin = Pad(3, 2, 6, 3); drop->Margin = Pad(3, 2, 6, 3); refresh->Margin = Pad(3, 2, 3, 3);
    toolbar->Controls->Add(enroll); toolbar->Controls->Add(drop); toolbar->Controls->Add(refresh);

    _availableGrid = MakeGrid();
    _currentGrid = MakeGrid();
    TableLayoutPanel^ regLayout = gcnew TableLayoutPanel();
    regLayout->Dock = DockStyle::Fill; regLayout->ColumnCount = 1; regLayout->RowCount = 5; regLayout->Margin = Pad(0); regLayout->Padding = Pad(0);
    regLayout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    regLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 52.0f));
    regLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 28.0f));
    regLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 55.0f));
    regLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 28.0f));
    regLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 45.0f));
    regLayout->Controls->Add(toolbar, 0, 0);
    regLayout->Controls->Add(MakeCaption("Available course sections (current semester)"), 0, 1);
    regLayout->Controls->Add(_availableGrid, 0, 2);
    regLayout->Controls->Add(MakeCaption("My current registrations"), 0, 3);
    regLayout->Controls->Add(_currentGrid, 0, 4);
    registration->Controls->Add(regLayout);
    _tabs->TabPages->Add(registration);

    // ---- Transcript ----
    TabPage^ transcript = gcnew TabPage("My transcript");
    transcript->BackColor = Canvas();
    FlowLayoutPanel^ tToolbar = gcnew FlowLayoutPanel();
    tToolbar->Dock = DockStyle::Fill; tToolbar->WrapContents = true; tToolbar->Padding = Pad(8, 8, 8, 0);
    Button^ refreshT = MakeButton("Refresh transcript", gcnew EventHandler(this, &DashboardForm::RefreshStudentData), 0); refreshT->Margin = Pad(3);
    Button^ exportT = MakeButton("Export CSV", gcnew EventHandler(this, &DashboardForm::ExportTranscript), 0); exportT->Margin = Pad(3);
    tToolbar->Controls->Add(refreshT); tToolbar->Controls->Add(exportT);
    _transcriptGrid = MakeGrid();
    TableLayoutPanel^ tLayout = gcnew TableLayoutPanel();
    tLayout->Dock = DockStyle::Fill; tLayout->ColumnCount = 1; tLayout->RowCount = 2; tLayout->Margin = Pad(0); tLayout->Padding = Pad(0);
    tLayout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    tLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 52.0f));
    tLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    tLayout->Controls->Add(tToolbar, 0, 0);
    tLayout->Controls->Add(_transcriptGrid, 0, 1);
    transcript->Controls->Add(tLayout);
    _tabs->TabPages->Add(transcript);

    // ---- Fees ----
    TabPage^ fees = gcnew TabPage("My fees");
    fees->BackColor = Canvas();
    FlowLayoutPanel^ fToolbar = gcnew FlowLayoutPanel();
    fToolbar->Dock = DockStyle::Fill; fToolbar->WrapContents = true; fToolbar->Padding = Pad(8, 8, 8, 0);
    Button^ refreshF = MakeButton("Refresh fees", gcnew EventHandler(this, &DashboardForm::RefreshStudentData), 0); refreshF->Margin = Pad(3);
    fToolbar->Controls->Add(refreshF);
    _feesGrid = MakeGrid();
    TableLayoutPanel^ fLayout = gcnew TableLayoutPanel();
    fLayout->Dock = DockStyle::Fill; fLayout->ColumnCount = 1; fLayout->RowCount = 2; fLayout->Margin = Pad(0); fLayout->Padding = Pad(0);
    fLayout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
    fLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 52.0f));
    fLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
    fLayout->Controls->Add(fToolbar, 0, 0);
    fLayout->Controls->Add(_feesGrid, 0, 1);
    fees->Controls->Add(fLayout);
    _tabs->TabPages->Add(fees);

    LoadStudentTranscript();
}

void DashboardForm::LoadStudentRegistration() {
    _availableGrid->DataSource = AcademicService::GetAvailableSections(_session->PersonId);
    _currentGrid->DataSource = AcademicService::GetCurrentRegistrations(_session->PersonId);
}

void DashboardForm::EnrollStudent(Object^ sender, EventArgs^ e) {
    try {
        if (_availableGrid->CurrentRow == nullptr) throw gcnew InvalidOperationException("Select a course section first.");
        Int64 sectionId = Convert::ToInt64(_availableGrid->CurrentRow->Cells["section_id"]->Value);
        AcademicService::Enroll(_session->PersonId, sectionId);
        AuditService::Log(_session->UserId, "ENROLL", "enrollments", sectionId.ToString(), "Registered for section");
        MessageBox::Show(this, "Course registration completed.", "UARMS", MessageBoxButtons::OK, MessageBoxIcon::Information);
        LoadStudentTranscript();
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::DropCourse(Object^ sender, EventArgs^ e) {
    try {
        if (_currentGrid->CurrentRow == nullptr) throw gcnew InvalidOperationException("Select one of your current registrations first.");
        Int64 enrollmentId = Convert::ToInt64(_currentGrid->CurrentRow->Cells["enrollment_id"]->Value);
        String^ course = Convert::ToString(_currentGrid->CurrentRow->Cells["course_code"]->Value);
        if (MessageBox::Show(this, "Drop " + course + "? Graded courses cannot be dropped.", "Confirm drop",
            MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes) return;
        AcademicService::Withdraw(_session->PersonId, enrollmentId);
        AuditService::Log(_session->UserId, "DROP", "enrollments", enrollmentId.ToString(), "Dropped " + course);
        LoadStudentTranscript();
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::RefreshStudentData(Object^ sender, EventArgs^ e) {
    LoadStudentTranscript();
}

void DashboardForm::LoadStudentTranscript() {
    try {
        if (_transcriptGrid != nullptr) _transcriptGrid->DataSource = AcademicService::GetTranscript(_session->PersonId);
        if (_availableGrid != nullptr && _currentGrid != nullptr) LoadStudentRegistration();
        if (_feesGrid != nullptr) _feesGrid->DataSource = AcademicService::GetStudentFees(_session->PersonId);
        RefreshSummary();
        _statusLabel->Text = "Records refreshed.";
    }
    catch (Exception^ ex) { ShowError(ex); }
}

void DashboardForm::ExportTranscript(Object^ sender, EventArgs^ e) {
    try { ExportGridToCsv(this, _transcriptGrid, "transcript_" + _session->Username); }
    catch (Exception^ ex) { ShowError(ex); }
}
