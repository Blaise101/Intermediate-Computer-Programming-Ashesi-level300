#pragma once

// frmCourses.h - Step 40: Adding and Managing Courses
// Table: courses (id, Programme [FK -> programmes.id], Level, Semester,
//                 CourseCode, CourseTitle, CourseCredit)

namespace AshesiMIS {

	using namespace MySql::Data::MySqlClient;
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmCourses : public System::Windows::Forms::Form
	{
	public:
		frmCourses(void)
		{
			InitializeComponent();
			// Programme drop-down and grid are loaded in the constructor (as the lab requires)
			try {
				LoadProgrammes();
				LoadGrid();
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
		}

	protected:
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		String^ ConnectionStr = "datasource=localhost; port=3307;username=blaisedb; password=blaise; database=ashesimis;";
		int globalCourseId = 0;   // id of the course currently selected

		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::Label^ lblProgramme;
		System::Windows::Forms::ComboBox^ cmbProgramme;
		System::Windows::Forms::Label^ lblLevel;
		System::Windows::Forms::ComboBox^ cmbLevel;
		System::Windows::Forms::Label^ lblSemester;
		System::Windows::Forms::ComboBox^ cmbSemester;
		System::Windows::Forms::Label^ lblCourseCode;
		System::Windows::Forms::TextBox^ txtCourseCode;
		System::Windows::Forms::Label^ lblCourseTitle;
		System::Windows::Forms::TextBox^ txtCourseTitle;
		System::Windows::Forms::Label^ lblCredit;
		System::Windows::Forms::ComboBox^ cmbCredit;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnCancel;
		System::Windows::Forms::DataGridView^ dataGridView1;
		System::Windows::Forms::Label^ lblFind;
		System::Windows::Forms::TextBox^ txtFind;
		System::Windows::Forms::Button^ btnFind;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cmbProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->lblLevel = (gcnew System::Windows::Forms::Label());
			this->cmbLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourseCode = (gcnew System::Windows::Forms::Label());
			this->txtCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->lblCourseTitle = (gcnew System::Windows::Forms::Label());
			this->txtCourseTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblCredit = (gcnew System::Windows::Forms::Label());
			this->cmbCredit = (gcnew System::Windows::Forms::ComboBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->lblFind = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTitle->Location = System::Drawing::Point(0, 15);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(660, 30);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Programme Courses";
			this->lblTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// lblProgramme
			// 
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(40, 68);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->TabIndex = 1;
			this->lblProgramme->Text = L"Programme:";
			// 
			// cmbProgramme
			// 
			this->cmbProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbProgramme->Location = System::Drawing::Point(200, 65);
			this->cmbProgramme->Name = L"cmbProgramme";
			this->cmbProgramme->Size = System::Drawing::Size(420, 25);
			this->cmbProgramme->TabIndex = 2;
			// 
			// lblLevel
			// 
			this->lblLevel->AutoSize = true;
			this->lblLevel->Location = System::Drawing::Point(40, 108);
			this->lblLevel->Name = L"lblLevel";
			this->lblLevel->TabIndex = 3;
			this->lblLevel->Text = L"Level:";
			// 
			// cmbLevel
			// 
			this->cmbLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLevel->Items->AddRange(gcnew cli::array<System::Object^>(7) { L"100", L"200", L"300", L"400", L"500", L"600", L"700" });
			this->cmbLevel->Location = System::Drawing::Point(200, 105);
			this->cmbLevel->Name = L"cmbLevel";
			this->cmbLevel->Size = System::Drawing::Size(120, 25);
			this->cmbLevel->TabIndex = 4;
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(40, 148);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->TabIndex = 5;
			this->lblSemester->Text = L"Semester:";
			// 
			// cmbSemester
			// 
			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Semester 1", L"Semester 2", L"Summer" });
			this->cmbSemester->Location = System::Drawing::Point(200, 145);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(160, 25);
			this->cmbSemester->TabIndex = 6;
			// 
			// lblCourseCode
			// 
			this->lblCourseCode->AutoSize = true;
			this->lblCourseCode->Location = System::Drawing::Point(40, 188);
			this->lblCourseCode->Name = L"lblCourseCode";
			this->lblCourseCode->TabIndex = 7;
			this->lblCourseCode->Text = L"Course Code:";
			// 
			// txtCourseCode
			// 
			this->txtCourseCode->Location = System::Drawing::Point(200, 185);
			this->txtCourseCode->MaxLength = 50;
			this->txtCourseCode->Name = L"txtCourseCode";
			this->txtCourseCode->Size = System::Drawing::Size(160, 24);
			this->txtCourseCode->TabIndex = 8;
			// 
			// lblCourseTitle
			// 
			this->lblCourseTitle->AutoSize = true;
			this->lblCourseTitle->Location = System::Drawing::Point(40, 228);
			this->lblCourseTitle->Name = L"lblCourseTitle";
			this->lblCourseTitle->TabIndex = 9;
			this->lblCourseTitle->Text = L"Course Title:";
			// 
			// txtCourseTitle
			// 
			this->txtCourseTitle->Location = System::Drawing::Point(200, 225);
			this->txtCourseTitle->MaxLength = 300;
			this->txtCourseTitle->Name = L"txtCourseTitle";
			this->txtCourseTitle->Size = System::Drawing::Size(420, 24);
			this->txtCourseTitle->TabIndex = 10;
			// 
			// lblCredit
			// 
			this->lblCredit->AutoSize = true;
			this->lblCredit->Location = System::Drawing::Point(40, 268);
			this->lblCredit->Name = L"lblCredit";
			this->lblCredit->TabIndex = 11;
			this->lblCredit->Text = L"Course Credit:";
			// 
			// cmbCredit
			// 
			this->cmbCredit->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCredit->Items->AddRange(gcnew cli::array<System::Object^>(4) { L"1", L"2", L"3", L"4" });
			this->cmbCredit->Location = System::Drawing::Point(200, 265);
			this->cmbCredit->Name = L"cmbCredit";
			this->cmbCredit->Size = System::Drawing::Size(80, 25);
			this->cmbCredit->TabIndex = 12;
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(200, 312);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(100, 34);
			this->btnSave->TabIndex = 13;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmCourses::btnSave_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Location = System::Drawing::Point(310, 312);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(100, 34);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Location = System::Drawing::Point(420, 312);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(95, 34);
			this->btnDelete->TabIndex = 15;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourses::btnDelete_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(525, 312);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(95, 34);
			this->btnCancel->TabIndex = 16;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmCourses::btnCancel_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::FromArgb(170, 170, 170);
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(40, 365);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(580, 180);
			this->dataGridView1->TabIndex = 17;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourses::dataGridView1_CellClick);
			// 
			// lblFind
			// 
			this->lblFind->AutoSize = true;
			this->lblFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFind->Location = System::Drawing::Point(170, 566);
			this->lblFind->Name = L"lblFind";
			this->lblFind->TabIndex = 18;
			this->lblFind->Text = L"Find Programme:";
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(340, 563);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(170, 24);
			this->txtFind->TabIndex = 19;
			// 
			// btnFind
			// 
			this->btnFind->Location = System::Drawing::Point(525, 560);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(95, 30);
			this->btnFind->TabIndex = 20;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmCourses::btnFind_Click);
			// 
			// frmCourses
			// 
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->ClientSize = System::Drawing::Size(660, 610);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblFind);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cmbCredit);
			this->Controls->Add(this->lblCredit);
			this->Controls->Add(this->txtCourseTitle);
			this->Controls->Add(this->lblCourseTitle);
			this->Controls->Add(this->txtCourseCode);
			this->Controls->Add(this->lblCourseCode);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->cmbLevel);
			this->Controls->Add(this->lblLevel);
			this->Controls->Add(this->cmbProgramme);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->lblTitle);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->Name = L"frmCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Courses";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		// =====================================================================
		//  Helpers
		// =====================================================================

		void ShowDbError(Exception^ ex)
		{
			MessageBox::Show("Database Error: " + ex->Message, "Database Error",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// Fills the Programme combo box (shows the name, stores the id).
		void LoadProgrammes()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
					"SELECT id, Programme FROM programmes ORDER BY Programme", conn);
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				cmbProgramme->DisplayMember = "Programme";
				cmbProgramme->ValueMember = "id";
				cmbProgramme->DataSource = dt;
				cmbProgramme->SelectedIndex = -1;
			}
			finally {
				conn->Close();
			}
		}

		// Grid columns: 0 id | 1 ProgrammeId (hidden) | 2 Programme | 3 Level | 4 Semester
		//               | 5 CourseCode | 6 CourseTitle | 7 CourseCredit
		void ShowGrid(DataTable^ dt)
		{
			dataGridView1->DataSource = dt;
			if (dataGridView1->Columns->Count >= 8) {
				dataGridView1->Columns[0]->Width = 50;
				dataGridView1->Columns[1]->Visible = false;
				dataGridView1->Columns[2]->Width = 160;
				dataGridView1->Columns[3]->Width = 60;
				dataGridView1->Columns[4]->Width = 100;
				dataGridView1->Columns[5]->Width = 90;
				dataGridView1->Columns[6]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
				dataGridView1->Columns[7]->Width = 60;
				dataGridView1->Columns[7]->HeaderText = "Credit";
			}
		}

		// filter = "" loads all courses, otherwise courses of programmes whose name contains the filter
		void LoadGrid(String^ filter)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				String^ sql =
					"SELECT c.id, c.Programme AS ProgrammeId, p.Programme AS Programme, "
					"c.`Level`, c.Semester, c.CourseCode, c.CourseTitle, c.CourseCredit "
					"FROM courses c INNER JOIN programmes p ON p.id = c.Programme ";
				if (filter->Length > 0) {
					sql += "WHERE p.Programme LIKE @filter ";
				}
				sql += "ORDER BY c.id DESC";

				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(sql, conn);
				if (filter->Length > 0) {
					da->SelectCommand->Parameters->AddWithValue("@filter", "%" + filter + "%");
				}
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				ShowGrid(dt);

				if (filter->Length > 0 && dt->Rows->Count == 0) {
					MessageBox::Show("No courses found for programme '" + filter + "'", "Find Programme",
						MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
			}
			finally {
				conn->Close();
			}
		}

		void LoadGrid()
		{
			LoadGrid("");
		}

		void ClearInputs()
		{
			cmbProgramme->SelectedIndex = -1;
			cmbLevel->SelectedIndex = -1;
			cmbSemester->SelectedIndex = -1;
			txtCourseCode->Text = "";
			txtCourseTitle->Text = "";
			cmbCredit->SelectedIndex = -1;
			txtFind->Text = "";
			globalCourseId = 0;
		}

		bool InputsValid()
		{
			String^ problem = nullptr;
			if (cmbProgramme->SelectedIndex < 0)                problem = "Please select a Programme";
			else if (cmbLevel->SelectedIndex < 0)               problem = "Please select the Level";
			else if (cmbSemester->SelectedIndex < 0)            problem = "Please select the Semester";
			else if (txtCourseCode->Text->Trim()->Length == 0)  problem = "Please enter the Course Code";
			else if (txtCourseTitle->Text->Trim()->Length == 0) problem = "Please enter the Course Title";
			else if (cmbCredit->SelectedIndex < 0)              problem = "Please select the Course Credit";

			if (problem != nullptr) {
				MessageBox::Show(problem, "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// Adds the six input values as parameters to a command.
		void AddInputParameters(MySqlCommand^ cmd)
		{
			cmd->Parameters->AddWithValue("@programme", Convert::ToInt32(cmbProgramme->SelectedValue));
			cmd->Parameters->AddWithValue("@level", Convert::ToInt32(cmbLevel->SelectedItem->ToString()));
			cmd->Parameters->AddWithValue("@semester", cmbSemester->SelectedItem->ToString());
			cmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
			cmd->Parameters->AddWithValue("@title", txtCourseTitle->Text->Trim());
			cmd->Parameters->AddWithValue("@credit", Convert::ToInt32(cmbCredit->SelectedItem->ToString()));
		}

		// =====================================================================
		//  Event handlers
		// =====================================================================

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!InputsValid()) return;

			bool saved = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				// a course code may only be registered once
				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM courses WHERE CourseCode = @code", conn);
				check->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("This Course Code already exists", "Data Entry Error",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ insert = gcnew MySqlCommand(
						"INSERT INTO courses(Programme, `Level`, Semester, CourseCode, CourseTitle, CourseCredit) "
						"VALUES (@programme, @level, @semester, @code, @title, @credit)", conn);
					AddInputParameters(insert);
					insert->ExecuteNonQuery();
					saved = true;
				}
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}

			if (saved) {
				MessageBox::Show("Course saved successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (globalCourseId == 0) {
				MessageBox::Show("Select a course from the grid first",
					"Select Course", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!InputsValid()) return;

			bool updated = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM courses WHERE CourseCode = @code AND id <> @id", conn);
				check->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
				check->Parameters->AddWithValue("@id", globalCourseId);
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("Another course already uses this Course Code", "Data Entry Error",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ update = gcnew MySqlCommand(
						"UPDATE courses SET Programme = @programme, `Level` = @level, Semester = @semester, "
						"CourseCode = @code, CourseTitle = @title, CourseCredit = @credit WHERE id = @id", conn);
					AddInputParameters(update);
					update->Parameters->AddWithValue("@id", globalCourseId);
					updated = update->ExecuteNonQuery() > 0;
					if (!updated) {
						MessageBox::Show("Course was not updated (it may no longer exist)");
					}
				}
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}

			if (updated) {
				MessageBox::Show("Update is successful");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
			if (globalCourseId == 0) {
				MessageBox::Show("Select a course from the grid first",
					"Select Course", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete course '" + txtCourseCode->Text->Trim() + "'?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			bool deleted = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM courses WHERE id = @id", conn);
				cmd->Parameters->AddWithValue("@id", globalCourseId);
				deleted = cmd->ExecuteNonQuery() > 0;
				if (!deleted) {
					MessageBox::Show("Course was not deleted");
				}
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}

			if (deleted) {
				MessageBox::Show("The course is deleted successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadGrid(txtFind->Text->Trim());   // empty text shows all courses again
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
		}

		System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
			this->Close();
		}

		// Clicking a grid row copies it into the input controls for Update / Delete
		System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0 || dataGridView1->Columns->Count < 8) return;
			DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
			if (row->Cells[0]->Value == nullptr) return;

			globalCourseId = Convert::ToInt32(row->Cells[0]->Value);
			cmbProgramme->SelectedValue = Convert::ToInt32(row->Cells[1]->Value);
			cmbLevel->SelectedIndex = cmbLevel->FindStringExact(Convert::ToString(row->Cells[3]->Value));
			cmbSemester->SelectedIndex = cmbSemester->FindStringExact(Convert::ToString(row->Cells[4]->Value));
			txtCourseCode->Text = Convert::ToString(row->Cells[5]->Value);
			txtCourseTitle->Text = Convert::ToString(row->Cells[6]->Value);
			cmbCredit->SelectedIndex = cmbCredit->FindStringExact(Convert::ToString(row->Cells[7]->Value));
		}
	};
}