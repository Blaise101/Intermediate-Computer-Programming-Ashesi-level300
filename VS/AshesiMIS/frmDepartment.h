#pragma once

namespace AshesiMIS {

	using namespace MySql::Data::MySqlClient;
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Department maintenance form (MDI child of frmMain)
	/// </summary>
	public ref class frmDepartment : public System::Windows::Forms::Form
	{
	public:
		frmDepartment(void)
		{
			InitializeComponent();
			// The grid is loaded in frmDepartment_Load so that a database
			// problem shows a message instead of crashing the constructor.
		}

	protected:
		~frmDepartment()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		String^ ConnectionStr = "datasource=localhost; port=3307;username=blaisedb; password=blaise; database=ashesimis;";
		int globalDeptId = 0; 
		System::Windows::Forms::Label^ label1;             
		System::Windows::Forms::MaskedTextBox^ deptBox;    
		System::Windows::Forms::Button^ savebtn;
		System::Windows::Forms::Button^ updateBtn;
		System::Windows::Forms::Button^ deletebtn;
		System::Windows::Forms::Button^ cancelbtn;
		System::Windows::Forms::DataGridView^ dataGridView1;
		System::Windows::Forms::Label^ lblDeptId;            // "Department ID:" (was txtDepartment)
		System::Windows::Forms::MaskedTextBox^ txtFind;      // id to search for
		System::Windows::Forms::Button^ findbtn;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->deptBox = (gcnew System::Windows::Forms::MaskedTextBox());
			this->savebtn = (gcnew System::Windows::Forms::Button());
			this->findbtn = (gcnew System::Windows::Forms::Button());
			this->deletebtn = (gcnew System::Windows::Forms::Button());
			this->cancelbtn = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->lblDeptId = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::MaskedTextBox());
			this->updateBtn = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(29, 48);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(143, 26);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Department:";
			// 
			// deptBox
			// 
			this->deptBox->Location = System::Drawing::Point(198, 48);
			this->deptBox->Name = L"deptBox";
			this->deptBox->Size = System::Drawing::Size(508, 26);
			this->deptBox->TabIndex = 1;
			// 
			// savebtn
			// 
			this->savebtn->BackColor = System::Drawing::Color::WhiteSmoke;
			this->savebtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->savebtn->Location = System::Drawing::Point(198, 99);
			this->savebtn->Name = L"savebtn";
			this->savebtn->Size = System::Drawing::Size(104, 42);
			this->savebtn->TabIndex = 2;
			this->savebtn->Text = L"Save";
			this->savebtn->UseVisualStyleBackColor = false;
			this->savebtn->Click += gcnew System::EventHandler(this, &frmDepartment::savebtn_Click);
			// 
			// findbtn
			// 
			this->findbtn->BackColor = System::Drawing::Color::WhiteSmoke;
			this->findbtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->findbtn->Location = System::Drawing::Point(602, 337);
			this->findbtn->Name = L"findbtn";
			this->findbtn->Size = System::Drawing::Size(104, 42);
			this->findbtn->TabIndex = 3;
			this->findbtn->Text = L"Find";
			this->findbtn->UseVisualStyleBackColor = false;
			this->findbtn->Click += gcnew System::EventHandler(this, &frmDepartment::findbtn_Click);
			// 
			// deletebtn
			// 
			this->deletebtn->BackColor = System::Drawing::Color::WhiteSmoke;
			this->deletebtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->deletebtn->Location = System::Drawing::Point(456, 99);
			this->deletebtn->Name = L"deletebtn";
			this->deletebtn->Size = System::Drawing::Size(124, 42);
			this->deletebtn->TabIndex = 4;
			this->deletebtn->Text = L"Delete";
			this->deletebtn->UseVisualStyleBackColor = false;
			this->deletebtn->Click += gcnew System::EventHandler(this, &frmDepartment::deletebtn_Click);
			// 
			// cancelbtn
			// 
			this->cancelbtn->BackColor = System::Drawing::Color::WhiteSmoke;
			this->cancelbtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cancelbtn->Location = System::Drawing::Point(586, 99);
			this->cancelbtn->Name = L"cancelbtn";
			this->cancelbtn->Size = System::Drawing::Size(120, 42);
			this->cancelbtn->TabIndex = 5;
			this->cancelbtn->Text = L"Cancel";
			this->cancelbtn->UseVisualStyleBackColor = false;
			this->cancelbtn->Click += gcnew System::EventHandler(this, &frmDepartment::cancelbtn_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(201, 169);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->RowTemplate->Height = 28;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(504, 152);
			this->dataGridView1->TabIndex = 6;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmDepartment::dataGridView1_CellClick);
			// 
			// lblDeptId
			// 
			this->lblDeptId->AutoSize = true;
			this->lblDeptId->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDeptId->Location = System::Drawing::Point(238, 347);
			this->lblDeptId->Name = L"lblDeptId";
			this->lblDeptId->Size = System::Drawing::Size(174, 26);
			this->lblDeptId->TabIndex = 7;
			this->lblDeptId->Text = L"Department ID:";
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(427, 347);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(162, 26);
			this->txtFind->TabIndex = 8;
			// 
			// updateBtn
			// 
			this->updateBtn->BackColor = System::Drawing::Color::WhiteSmoke;
			this->updateBtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->updateBtn->Location = System::Drawing::Point(308, 99);
			this->updateBtn->Name = L"updateBtn";
			this->updateBtn->Size = System::Drawing::Size(142, 42);
			this->updateBtn->TabIndex = 9;
			this->updateBtn->Text = L"Update";
			this->updateBtn->UseVisualStyleBackColor = false;
			this->updateBtn->Click += gcnew System::EventHandler(this, &frmDepartment::updateBtn_Click);
			// 
			// frmDepartment
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::Firebrick;
			this->ClientSize = System::Drawing::Size(884, 436);
			this->Controls->Add(this->updateBtn);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblDeptId);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->cancelbtn);
			this->Controls->Add(this->deletebtn);
			this->Controls->Add(this->findbtn);
			this->Controls->Add(this->savebtn);
			this->Controls->Add(this->deptBox);
			this->Controls->Add(this->label1);
			this->Name = L"frmDepartment";
			this->Text = L"Department";
			this->Load += gcnew System::EventHandler(this, &frmDepartment::frmDepartment_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Binds a table to the grid and sets the column layout.
		void ShowGrid(DataTable^ dt)
		{
			dataGridView1->DataSource = dt;
			if (dataGridView1->Columns->Count > 1) {
				dataGridView1->Columns[0]->Width = 50;
				dataGridView1->Columns[1]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
			}
		}

		// Loads every department (newest first) into the grid.
		// Uses its own connection that is always closed; errors go to the caller.
		void LoadGrid()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
					"SELECT * FROM department ORDER BY id DESC", conn);
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				ShowGrid(dt);
			}
			finally {
				conn->Close();
			}
		}

		// Clears the input boxes and forgets the selected department.
		void ClearInputs()
		{
			deptBox->Text = "";
			txtFind->Text = "";
			globalDeptId = 0;
		}

		void ShowDbError(Exception^ ex)
		{
			MessageBox::Show("Database Error: " + ex->Message, "Database Error",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void frmDepartment_Load(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadGrid();
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
		}

		// ---- SAVE (insert) -------------------------------------------------
		System::Void savebtn_Click(System::Object^ sender, System::EventArgs^ e) {
			String^ department = deptBox->Text->Trim();
			if (department->Length == 0) {
				MessageBox::Show("Please Enter Department", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			bool saved = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				// duplicate check
				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM department WHERE Department = @department", conn);
				check->Parameters->AddWithValue("@department", department);
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("Department already exists", "Data Entry Error",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ insert = gcnew MySqlCommand(
						"INSERT INTO department(Department) VALUES (@department)", conn);
					insert->Parameters->AddWithValue("@department", department);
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
				MessageBox::Show("Department saved successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		// ---- FIND (by id) ----------------------------------------------------
		System::Void findbtn_Click(System::Object^ sender, System::EventArgs^ e) {
			int departmentID = 0;
			// TryParse avoids a crash when the box is empty or not a number
			if (!Int32::TryParse(txtFind->Text->Trim(), departmentID) || departmentID <= 0) {
				MessageBox::Show("Please enter a valid Department ID", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
					"SELECT * FROM department WHERE id = @deptID", conn);
				da->SelectCommand->Parameters->AddWithValue("@deptID", departmentID);
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);

				if (dt->Rows->Count > 0) {
					DataRow^ row = dt->Rows[0];
					globalDeptId = Convert::ToInt32(row[L"id"]);
					deptBox->Text = Convert::ToString(row[L"Department"]);
					ShowGrid(dt);   // grid shows only the record that was found
				}
				else {
					MessageBox::Show("The Department ID does not exist", "Data Entry Error",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
			}
			catch (Exception^ ex) {
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}
		}

		// ---- UPDATE ----------------------------------------------------------
		System::Void updateBtn_Click(System::Object^ sender, System::EventArgs^ e) {
			String^ department = deptBox->Text->Trim();
			if (globalDeptId == 0 || department->Length == 0) {
				MessageBox::Show("Select or Find a department first, then edit its name",
					"Select Department", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			bool updated = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();

				// make sure another department does not already use this name
				MySqlCommand^ check = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM department WHERE Department = @department AND id <> @deptID", conn);
				check->Parameters->AddWithValue("@department", department);
				check->Parameters->AddWithValue("@deptID", globalDeptId);
				int count = Convert::ToInt32(check->ExecuteScalar());

				if (count > 0) {
					MessageBox::Show("Another department already has this name", "Data Entry Error",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MySqlCommand^ update = gcnew MySqlCommand(
						"UPDATE department SET Department = @department WHERE id = @deptID", conn);
					update->Parameters->AddWithValue("@department", department);
					update->Parameters->AddWithValue("@deptID", globalDeptId);
					int rows = update->ExecuteNonQuery();
					if (rows > 0) {
						updated = true;
					}
					else {
						MessageBox::Show("Department was not updated (it may no longer exist)");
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

		// ---- DELETE ----------------------------------------------------------
		System::Void deletebtn_Click(System::Object^ sender, System::EventArgs^ e) {
			if (globalDeptId == 0 || deptBox->Text->Trim()->Length == 0) {
				MessageBox::Show("Select or Find a department to delete first",
					"Select Department", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			System::Windows::Forms::DialogResult answer = MessageBox::Show(
				"Delete department '" + deptBox->Text->Trim() + "'?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question);
			if (answer != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			bool deleted = false;
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"DELETE FROM department WHERE id = @deptID", conn);
				cmd->Parameters->AddWithValue("@deptID", globalDeptId);
				int rowsAffected = cmd->ExecuteNonQuery();

				if (rowsAffected > 0) {
					deleted = true;
				}
				else {
					MessageBox::Show("Department was not deleted");
				}
			}
			catch (Exception^ ex) {
				// e.g. the department is still used by another table (foreign key)
				ShowDbError(ex);
			}
			finally {
				conn->Close();
			}

			if (deleted) {
				MessageBox::Show("The department is deleted successfully");
				ClearInputs();
				try { LoadGrid(); }
				catch (Exception^ ex) { ShowDbError(ex); }
			}
		}

		System::Void cancelbtn_Click(System::Object^ sender, System::EventArgs^ e) {
			this->Close();
		}

		System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0 || dataGridView1->Columns->Count < 2) {
				return;
			}
			DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
			if (row->Cells[0]->Value == nullptr) {
				return;
			}
			globalDeptId = Convert::ToInt32(row->Cells[0]->Value);
			deptBox->Text = Convert::ToString(row->Cells[1]->Value);
			txtFind->Text = Convert::ToString(globalDeptId);
		}
	};
}