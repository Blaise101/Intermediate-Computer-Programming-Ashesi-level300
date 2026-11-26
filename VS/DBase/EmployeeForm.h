#pragma once

namespace DBase {

	using namespace MySql::Data::MySqlClient;
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::IO;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	/// <summary>
	/// Summary for EmployeeForm
	/// </summary>
	public ref class EmployeeForm : public System::Windows::Forms::Form
	{
	public:
		MySqlConnection^ sqlConn;
		EmployeeForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			sqlConn = gcnew MySqlConnection(
				"server=localhost;port=3307;database=ashesi;uid=blaisedb;password=blaise;"
			);
			try
			{
				sqlConn->Open();

				MessageBox::Show("MySQL Connected Successfully!");

				sqlConn->Close();
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Connection Failed: " + ex->Message);
			}
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~EmployeeForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::TextBox^ textBox2;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::DateTimePicker^ dateTimePicker1;
	private: System::Windows::Forms::DateTimePicker^ dateTimePicker2;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::BindingSource^ bindingSource1;

	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::RichTextBox^ richTextBox1;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::PictureBox^ pbPicture;

	private: System::Windows::Forms::ComboBox^ comboBox1;
	private: System::Windows::Forms::Button^ button2;

	private: System::ComponentModel::IContainer^ components;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->dateTimePicker1 = (gcnew System::Windows::Forms::DateTimePicker());
			this->dateTimePicker2 = (gcnew System::Windows::Forms::DateTimePicker());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->bindingSource1 = (gcnew System::Windows::Forms::BindingSource(this->components));
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->richTextBox1 = (gcnew System::Windows::Forms::RichTextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->pbPicture = (gcnew System::Windows::Forms::PictureBox());
			this->comboBox1 = (gcnew System::Windows::Forms::ComboBox());
			this->button2 = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->bindingSource1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbPicture))->BeginInit();
			this->SuspendLayout();
			// 
			// contextMenuStrip1
			// 
			this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
			this->contextMenuStrip1->Name = L"contextMenuStrip1";
			this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(66, 47);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(90, 20);
			this->label1->TabIndex = 1;
			this->label1->Text = L"First Name:";
			this->label1->Click += gcnew System::EventHandler(this, &EmployeeForm::label1_Click);
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(249, 47);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(244, 26);
			this->textBox1->TabIndex = 2;
			// 
			// textBox2
			// 
			this->textBox2->Location = System::Drawing::Point(250, 79);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(243, 26);
			this->textBox2->TabIndex = 4;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(67, 79);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(90, 20);
			this->label2->TabIndex = 3;
			this->label2->Text = L"Last Name:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(65, 119);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(103, 20);
			this->label3->TabIndex = 5;
			this->label3->Text = L"Date of Birth:";
			// 
			// dateTimePicker1
			// 
			this->dateTimePicker1->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dateTimePicker1->Location = System::Drawing::Point(249, 116);
			this->dateTimePicker1->Name = L"dateTimePicker1";
			this->dateTimePicker1->Size = System::Drawing::Size(240, 26);
			this->dateTimePicker1->TabIndex = 6;
			this->dateTimePicker1->ValueChanged += gcnew System::EventHandler(this, &EmployeeForm::dateTimePicker1_ValueChanged);
			// 
			// dateTimePicker2
			// 
			this->dateTimePicker2->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dateTimePicker2->Location = System::Drawing::Point(249, 186);
			this->dateTimePicker2->Name = L"dateTimePicker2";
			this->dateTimePicker2->Size = System::Drawing::Size(240, 26);
			this->dateTimePicker2->TabIndex = 8;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(65, 189);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(81, 20);
			this->label4->TabIndex = 7;
			this->label4->Text = L"Hire Date:";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(67, 150);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(98, 20);
			this->label5->TabIndex = 9;
			this->label5->Text = L"Department:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(67, 222);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(155, 20);
			this->label6->TabIndex = 12;
			this->label6->Text = L"Residential Address:";
			// 
			// richTextBox1
			// 
			this->richTextBox1->Location = System::Drawing::Point(249, 222);
			this->richTextBox1->Name = L"richTextBox1";
			this->richTextBox1->Size = System::Drawing::Size(286, 76);
			this->richTextBox1->TabIndex = 14;
			this->richTextBox1->Text = L"";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(68, 307);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(57, 20);
			this->label7->TabIndex = 15;
			this->label7->Text = L"Salary:";
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(248, 304);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(244, 26);
			this->textBox3->TabIndex = 16;
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(193, 359);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(213, 33);
			this->button1->TabIndex = 17;
			this->button1->Text = L"Save";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &EmployeeForm::button1_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(72, 424);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->RowTemplate->Height = 28;
			this->dataGridView1->Size = System::Drawing::Size(984, 178);
			this->dataGridView1->TabIndex = 18;
			this->dataGridView1->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &EmployeeForm::dataGridView1_CellContentClick);
			// 
			// pbPicture
			// 
			this->pbPicture->BackColor = System::Drawing::Color::Red;
			this->pbPicture->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pbPicture->Location = System::Drawing::Point(817, 57);
			this->pbPicture->Name = L"pbPicture";
			this->pbPicture->Size = System::Drawing::Size(170, 151);
			this->pbPicture->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pbPicture->TabIndex = 19;
			this->pbPicture->TabStop = false;
			// 
			// comboBox1
			// 
			this->comboBox1->FormattingEnabled = true;
			this->comboBox1->Location = System::Drawing::Point(249, 152);
			this->comboBox1->Name = L"comboBox1";
			this->comboBox1->Size = System::Drawing::Size(240, 28);
			this->comboBox1->TabIndex = 20;
			// 
			// button2
			// 
			this->button2->Location = System::Drawing::Point(817, 237);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(170, 33);
			this->button2->TabIndex = 22;
			this->button2->Text = L"Upload";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &EmployeeForm::button2_Click);
			// 
			// EmployeeForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1159, 626);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->comboBox1);
			this->Controls->Add(this->pbPicture);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->textBox3);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->richTextBox1);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->dateTimePicker2);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->dateTimePicker1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label1);
			this->Name = L"EmployeeForm";
			this->Text = L"EmployeeForm";
			this->Load += gcnew System::EventHandler(this, &EmployeeForm::EmployeeForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->bindingSource1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbPicture))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void dateTimePicker1_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void EmployeeForm_Load(System::Object^ sender, System::EventArgs^ e) {
	try
	{
		sqlConn->Open();

		MySqlCommand^ sqlCmd = gcnew MySqlCommand(
			"SELECT Id, FName, LName, DOB, Department, HireDate, Salary, Address "
			"FROM employees",
			sqlConn
		);

		MySqlDataAdapter^ adapter =
			gcnew MySqlDataAdapter(sqlCmd);

		DataTable^ dt = gcnew DataTable();

		adapter->Fill(dt);

		dataGridView1->DataSource = dt;

		sqlConn->Close();
	}
	catch (Exception^ ex)
	{
		if (sqlConn->State == ConnectionState::Open)
			sqlConn->Close();

		MessageBox::Show(ex->Message);
	}
}
private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
	OpenFileDialog^ ofd = gcnew OpenFileDialog();

	ofd->InitialDirectory = "c:\\";

	ofd->Filter = "PNG Files (*.png)|*.png|JPG Files (*.jpg)|*.jpg|All Files (*.*)|*.*";
	ofd->FilterIndex = 3;
	ofd->RestoreDirectory = true;

	if (ofd->ShowDialog() == Windows::Forms::DialogResult::OK) {
		//DialogResult = ofd->ShowDialog();
		pbPicture->ImageLocation = ofd->FileName;
	}
}
public:	void clearBoxes()
	{
		textBox1->Text = "";
		textBox2->Text = "";
		comboBox1->Text = "";
		richTextBox1->Text = "";
		textBox3->Text = "";

		pbPicture->Image = nullptr;
		pbPicture->ImageLocation = "";
	}
private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {


	String^ firstName = textBox1->Text->Trim();
	String^ lastName = textBox2->Text->Trim();

	DateTime dob = dateTimePicker1->Value;
	String^ department = comboBox1->Text->Trim();
	DateTime hireDate = dateTimePicker2->Value;

	String^ address = richTextBox1->Text->Trim();
	double salary = Convert::ToDouble(textBox3->Text->Trim());

	array<unsigned char>^ employeePicture = nullptr;

	bool isValid = true;

	if (firstName->Length == 0) {
		MessageBox::Show("Please enter the first name");
		isValid = false;
	}

	if (lastName->Length == 0) {
		MessageBox::Show("Please enter the last name");
		isValid = false;
	}

	if (department->Length == 0) {
		MessageBox::Show("Please enter the department");
		isValid = false;
	}

	if (address->Length == 0) {
		MessageBox::Show("Please enter the address");
		isValid = false;
	}

	if (salary <= 0) {
		MessageBox::Show("Salary should be greater than 0");
		isValid = false;
	}

	if (String::IsNullOrEmpty(pbPicture->ImageLocation)) {
		MessageBox::Show("Please upload an employee picture");
		isValid = false;
	}

	if (!isValid) {
		return;
	}

	if (!String::IsNullOrEmpty(pbPicture->ImageLocation))
	{
		FileStream^ fs = gcnew FileStream(
			pbPicture->ImageLocation,
			FileMode::Open,
			FileAccess::Read
		);

		BinaryReader^ br = gcnew BinaryReader(fs);

		employeePicture = br->ReadBytes((int)fs->Length);

		br->Close();
		fs->Close();
	}


	try
	{
		sqlConn->Open();

		MySqlCommand^ sqlCmd = gcnew MySqlCommand(
			"INSERT INTO employees "
			"(FName, LName, DOB, Department, HireDate, Salary, Address, EmployeePicture) "
			"VALUES "
			"(@firstName, @lastName, @dob, @department, @hireDate, @salary, @address, @picture)",
			sqlConn
		);

		sqlCmd->Parameters->AddWithValue("@firstName", firstName);
		sqlCmd->Parameters->AddWithValue("@lastName", lastName);
		sqlCmd->Parameters->AddWithValue("@dob", dob.ToString("yyyy-MM-dd"));
		sqlCmd->Parameters->AddWithValue("@department", department);
		sqlCmd->Parameters->AddWithValue("@hireDate", hireDate.ToString("yyyy-MM-dd"));
		sqlCmd->Parameters->AddWithValue("@salary", salary);
		sqlCmd->Parameters->AddWithValue("@address", address);
		sqlCmd->Parameters->Add("@picture", MySqlDbType::LongBlob)->Value = employeePicture;

		sqlCmd->ExecuteNonQuery();

		sqlConn->Close();

		MessageBox::Show("Employee registered successfully!");

		EmployeeForm_Load(nullptr, nullptr);

		clearBoxes();
	}
	catch (Exception^ ex)
	{
		if (sqlConn->State == ConnectionState::Open)
			sqlConn->Close();

		MessageBox::Show("Error saving employee: " + ex->Message);
	}


}
private: System::Void dataGridView1_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
}
};
}
