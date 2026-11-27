#pragma once

#include "user.h"

namespace AshesiMIS {

	using namespace MySql::Data::MySqlClient;
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for newfrmLogin
	/// </summary>
	public ref class newfrmLogin : public System::Windows::Forms::Form
	{
	public:
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource=localhost; port=3307;username=blaisedb; password=blaise; database=ashesimis";
		User^ user = gcnew User();

		newfrmLogin(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//

			sqlConn->ConnectionString = ConnectionStr;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~newfrmLogin()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ emailBox;
	private: System::Windows::Forms::TextBox^ passwordBox;
	private: System::Windows::Forms::Button^ loginbtn;
	private: System::Windows::Forms::Button^ cancelbtn;


	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(newfrmLogin::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->emailBox = (gcnew System::Windows::Forms::TextBox());
			this->passwordBox = (gcnew System::Windows::Forms::TextBox());
			this->loginbtn = (gcnew System::Windows::Forms::Button());
			this->cancelbtn = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(206, 34);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(384, 37);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Welcome To Dashboard";
			this->label1->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft YaHei", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(68, 139);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(81, 30);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Email:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft YaHei", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(68, 181);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(125, 30);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Password:";
			// 
			// emailBox
			// 
			this->emailBox->Location = System::Drawing::Point(231, 144);
			this->emailBox->Name = L"emailBox";
			this->emailBox->Size = System::Drawing::Size(219, 26);
			this->emailBox->TabIndex = 3;
			// 
			// passwordBox
			// 
			this->passwordBox->Location = System::Drawing::Point(231, 185);
			this->passwordBox->Name = L"passwordBox";
			this->passwordBox->Size = System::Drawing::Size(219, 26);
			this->passwordBox->TabIndex = 4;
			// 
			// loginbtn
			// 
			this->loginbtn->Font = (gcnew System::Drawing::Font(L"Microsoft Tai Le", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->loginbtn->Location = System::Drawing::Point(231, 253);
			this->loginbtn->Name = L"loginbtn";
			this->loginbtn->Size = System::Drawing::Size(141, 45);
			this->loginbtn->TabIndex = 5;
			this->loginbtn->Text = L"Login";
			this->loginbtn->UseVisualStyleBackColor = true;
			this->loginbtn->Click += gcnew System::EventHandler(this, &newfrmLogin::loginbtn_Click);
			// 
			// cancelbtn
			// 
			this->cancelbtn->Font = (gcnew System::Drawing::Font(L"Microsoft Tai Le", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cancelbtn->Location = System::Drawing::Point(449, 253);
			this->cancelbtn->Name = L"cancelbtn";
			this->cancelbtn->Size = System::Drawing::Size(141, 45);
			this->cancelbtn->TabIndex = 6;
			this->cancelbtn->Text = L"Cancel";
			this->cancelbtn->UseVisualStyleBackColor = true;
			this->cancelbtn->Click += gcnew System::EventHandler(this, &newfrmLogin::cancelbtn_Click);
			// 
			// newfrmLogin
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::RosyBrown;
			this->ClientSize = System::Drawing::Size(797, 417);
			this->Controls->Add(this->cancelbtn);
			this->Controls->Add(this->loginbtn);
			this->Controls->Add(this->passwordBox);
			this->Controls->Add(this->emailBox);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"newfrmLogin";
			this->Text = L"AshesiMIS";
			this->Load += gcnew System::EventHandler(this, &newfrmLogin::newfrmLogin_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void cancelbtn_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

private: System::Void loginbtn_Click(System::Object^ sender, System::EventArgs^ e) {

	String^ email = emailBox->Text->Trim();
	String^ password = passwordBox->Text->Trim();

	if (email->Length == 0 || password->Length == 0) {
		MessageBox::Show("Please enter email and password");
		return;
	}

	try {

		sqlCmd->Parameters->Clear();

		sqlConn->Open();

		sqlCmd->Connection = sqlConn;
		sqlCmd->CommandText =
			"SELECT * FROM users WHERE email=@email AND password=@pwd";

		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@pwd", password);

		sqlDR = sqlCmd->ExecuteReader();

		if (sqlDR->Read()) {

			user->id = Convert::ToInt32(sqlDR["id"]);
			user->fName = sqlDR["FirstName"]->ToString();
			user->lName = sqlDR["LastName"]->ToString();
			user->email = sqlDR["Email"]->ToString();
			user->password = sqlDR["Password"]->ToString();
			user->roleNum = Convert::ToInt32(sqlDR["Role"]);

			MessageBox::Show("Hello " + user->fName);

			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}
		else {
			MessageBox::Show("Email or Password is incorrect");
		}

	}
	catch (Exception^ ex) {

		MessageBox::Show(
			"Failed to connect to database: " + ex->Message,
			"Database Error"
		);
	}
	finally {

		if (sqlDR != nullptr && !sqlDR->IsClosed)
			sqlDR->Close();

		if (sqlConn->State == ConnectionState::Open)
			sqlConn->Close();
	}
}

private: System::Void newfrmLogin_Load(System::Object^ sender, System::EventArgs^ e) {
}
};
}
