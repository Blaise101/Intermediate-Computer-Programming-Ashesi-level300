#pragma once

// frmProgrammes.h - Step 39: Adding and Managing Academic Programmes
// Table: programmes (id, Department [FK -> department.id], Programme, Programmetype)

namespace AshesiMIS {

	using namespace MySql::Data::MySqlClient;
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmProgrammes : public System::Windows::Forms::Form
	{
	public:
		frmProgrammes(void)
		{
			InitializeComponent();
			// Department drop-down and grid are loaded in the constructor (as the lab requires)
			try {
				LoadDepartments();
				LoadGrid();
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
		}

	protected:
		~frmProgrammes()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		String^ ConnectionStr = "datasource=localhost; port=3307;username=blaisedb; password=blaise; database=ashesimis;";
		int globalProgId = 0;   // id of the programme currently selected / found

		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cmbDepartment;
		System::Windows::Forms::Label^ lblProgramme;
		System::Windows::Forms::TextBox^ txtProgramme;
		System::Windows::Forms::Label^ lblType;
		System::Windows::Forms::ComboBox^ cmbType;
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
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->txtProgramme = (gcnew System::Windows::Forms::TextBox());
			this->lblType = (gcnew System::Windows::Forms::Label());
			this->cmbType = (gcnew System::Windows::Forms::ComboBox());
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
			this->lblTitle->Size = System::Drawing::Size(640, 30);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Academic Programmes";
			this->lblTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// lblDepartment
			// 
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(40, 68);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Size = System::Drawing::Size(144, 29);
			this->lblDepartment->TabIndex = 1;
			this->lblDepartment->Text = L"Department:";
			// 
			// cmbDepartment
			// 
			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->Location = System::Drawing::Point(290, 60);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(442, 37);
			this->cmbDepartment->TabIndex = 2;
			// 
			// lblProgramme
			// 
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(40, 108);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(146, 29);
			this->lblProgramme->TabIndex = 3;
			this->lblProgramme->Text = L"Programme:";
			// 
			// txtProgramme
			// 
			this->txtProgramme->Location = System::Drawing::Point(290, 108);
			this->txtProgramme->MaxLength = 200;
			this->txtProgramme->Name = L"txtProgramme";
			this->txtProgramme->Size = System::Drawing::Size(442, 33);
			this->txtProgramme->TabIndex = 4;
			// 
			// lblType
			// 
			this->lblType->AutoSize = true;
			this->lblType->Location = System::Drawing::Point(40, 148);
			this->lblType->Name = L"lblType";
			this->lblType->Size = System::Drawing::Size(207, 29);
			this->lblType->TabIndex = 5;
			this->lblType->Text = L"Programme Type:";
			// 
			// cmbType
			// 
			this->cmbType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbType->Items->AddRange(gcnew cli::array< System::Object^  >(5) { L"BSc", L"BA", L"MSc", L"MA", L"PhD" });
			this->cmbType->Location = System::Drawing::Point(290, 145);
			this->cmbType->Name = L"cmbType";
			this->cmbType->Size = System::Drawing::Size(223, 37);
			this->cmbType->TabIndex = 6;
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(290, 188);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(95, 34);
			this->btnSave->TabIndex = 7;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmProgrammes::btnSave_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Location = System::Drawing::Point(395, 188);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(118, 34);
			this->btnUpdate->TabIndex = 8;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmProgrammes::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Location = System::Drawing::Point(519, 188);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(95, 34);
			this->btnDelete->TabIndex = 9;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmProgrammes::btnDelete_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(632, 188);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(100, 34);
			this->btnCancel->TabIndex = 10;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmProgrammes::btnCancel_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(170)),
				static_cast<System::Int32>(static_cast<System::Byte>(170)), static_cast<System::Int32>(static_cast<System::Byte>(170)));
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(40, 245);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(692, 200);
			this->dataGridView1->TabIndex = 11;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmProgrammes::dataGridView1_CellClick);
			// 
			// lblFind
			// 
			this->lblFind->AutoSize = true;
			this->lblFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFind->Location = System::Drawing::Point(202, 474);
			this->lblFind->Name = L"lblFind";
			this->lblFind->Size = System::Drawing::Size(215, 29);
			this->lblFind->TabIndex = 12;
			this->lblFind->Text = L"Find Programme:";
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(444, 470);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(170, 33);
			this->txtFind->TabIndex = 13;
			// 
			// btnFind
			// 
			this->btnFind->Location = System::Drawing::Point(637, 466);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(95, 42);
			this->btnFind->TabIndex = 14;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmProgrammes::btnFind_Click);
			// 
			// frmProgrammes
			// 
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->ClientSize = System::Drawing::Size(883, 590);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblFind);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cmbType);
			this->Controls->Add(this->lblType);
			this->Controls->Add(this->txtProgramme);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->lblTitle);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->Name = L"frmProgrammes";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Programmes";
			this->Load += gcnew System::EventHandler(this, &frmProgrammes::frmProgrammes_Load);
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

		// Fills the Department combo box (shows the name, stores the id).
		void LoadDepartments()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
					"SELECT id, Department FROM department ORDER BY Department", conn);
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				cmbDepartment->DisplayMember = "Department";
				cmbDepartment->ValueMember = "id";
				cmbDepartment->DataSource = dt;
				cmbDepartment->SelectedIndex = -1;
			}
			finally {
				conn->Close();
			}
		}

		// Grid columns: 0 id | 1 DepartmentId (hidden) | 2 Department | 3 Programme | 4 Programmetype
		void ShowGrid(DataTable^ dt)
		{
			dataGridView1->DataSource = dt;
			if (dataGridView1->Columns->Count >= 5) {
				dataGridView1->Columns[0]->Width = 50;
				dataGridView1->Columns[1]->Visible = false;
				dataGridView1->Columns[2]->Width = 200;
				dataGridView1->Columns[3]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
				dataGridView1->Columns[4]->Width = 70;
				dataGridView1->Columns[4]->HeaderText = "Type";
			}
		}

		// filter = "" loads all programmes, otherwise programmes whose name contains the filter
		void LoadGrid(String^ filter)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				String^ sql =
					"SELECT p.id, p.Department AS DepartmentId, d.Department AS Department, "
					"p.Programme, p.Programmetype "
					"FROM programmes p INNER JOIN department d ON d.id = p.Department ";
				if (filter->Length > 0) {
					sql += "WHERE p.Programme LIKE @filter ";
				}
				sql += "ORDER BY p.id DESC";

				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(sql, conn);
				if (filter->Length > 0) {
					da->SelectCommand->Parameters->AddWithValue("@filter", "%" + filter + "%");
				}
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				ShowGrid(dt);

				if (filter->Length > 0 && dt->Rows->Count == 0) {
					MessageBox::Show("No programme matches '" + filter + "'", "Find Programme",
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
			cmbDepartment->SelectedIndex = -1;
			txtProgramme->Text = "";
			cmbType->SelectedIndex = -1;
			txtFind->Text = "";
			globalProgId = 0;
		}

		// Checks the three inputs; shows a message and returns false when something is missing.
		bool InputsValid()
		{
			if (cmbDepartment->SelectedIndex < 0) {
				MessageBox::Show("Please select a Department", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (txtProgramme->Text->Trim()->Length == 0) {
				MessageBox::Show("Please enter the Programme", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbType->SelectedIndex < 0) {
				MessageBox::Show("Please select the Programme Type", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// =====================================================================
		//  Event handlers
		// =====================================================================

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!InputsValid()) return;

			int deptId = Convert::ToInt32(cmbDepartment->SelectedValue);
			String^ programme = txtProgramme->Text->Trim();
			String^ type = cmbType->SelectedItem->ToString();

			bool saved = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM programmes WHERE Department = @dept AND Programme = @programme", conn);
				check->Parameters->AddWithValue("@dept", deptId);
				check->Parameters->AddWithValue("@programme", programme);
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("This programme already exists in the selected department",
						"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ insert = gcnew MySqlCommand(
						"INSERT INTO programmes(Department, Programme, Programmetype) "
						"VALUES (@dept, @programme, @type)", conn);
					insert->Parameters->AddWithValue("@dept", deptId);
					insert->Parameters->AddWithValue("@programme", programme);
					insert->Parameters->AddWithValue("@type", type);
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
				MessageBox::Show("Programme saved successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (globalProgId == 0) {
				MessageBox::Show("Select a programme from the grid (or Find it) first",
					"Select Programme", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!InputsValid()) return;

			int deptId = Convert::ToInt32(cmbDepartment->SelectedValue);
			String^ programme = txtProgramme->Text->Trim();
			String^ type = cmbType->SelectedItem->ToString();

			bool updated = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM programmes WHERE Department = @dept AND Programme = @programme AND id <> @id", conn);
				check->Parameters->AddWithValue("@dept", deptId);
				check->Parameters->AddWithValue("@programme", programme);
				check->Parameters->AddWithValue("@id", globalProgId);
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("Another programme with this name already exists in the department",
						"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ update = gcnew MySqlCommand(
						"UPDATE programmes SET Department = @dept, Programme = @programme, "
						"Programmetype = @type WHERE id = @id", conn);
					update->Parameters->AddWithValue("@dept", deptId);
					update->Parameters->AddWithValue("@programme", programme);
					update->Parameters->AddWithValue("@type", type);
					update->Parameters->AddWithValue("@id", globalProgId);
					updated = update->ExecuteNonQuery() > 0;
					if (!updated) {
						MessageBox::Show("Programme was not updated (it may no longer exist)");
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
			if (globalProgId == 0) {
				MessageBox::Show("Select a programme from the grid (or Find it) first",
					"Select Programme", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete programme '" + txtProgramme->Text->Trim() + "'?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			bool deleted = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM programmes WHERE id = @id", conn);
				cmd->Parameters->AddWithValue("@id", globalProgId);
				deleted = cmd->ExecuteNonQuery() > 0;
				if (!deleted) {
					MessageBox::Show("Programme was not deleted");
				}
			}
			catch (Exception^ ex) {
				// e.g. courses still exist for this programme (foreign key)
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}

			if (deleted) {
				MessageBox::Show("The programme is deleted successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadGrid(txtFind->Text->Trim());   // empty text shows all programmes again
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
			if (e->RowIndex < 0 || dataGridView1->Columns->Count < 5) return;
			DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
			if (row->Cells[0]->Value == nullptr) return;

			globalProgId = Convert::ToInt32(row->Cells[0]->Value);
			cmbDepartment->SelectedValue = Convert::ToInt32(row->Cells[1]->Value);
			txtProgramme->Text = Convert::ToString(row->Cells[3]->Value);
			cmbType->SelectedIndex = cmbType->FindStringExact(Convert::ToString(row->Cells[4]->Value));
		}
	private: System::Void frmProgrammes_Load(System::Object^ sender, System::EventArgs^ e) {
	}
};
}