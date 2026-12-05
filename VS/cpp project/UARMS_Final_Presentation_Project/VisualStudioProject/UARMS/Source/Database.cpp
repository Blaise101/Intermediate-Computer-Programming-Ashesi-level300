#include "..\Include\UARMS\Database.h"
using namespace UARMS;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::Text;

String^ Database::ReadSetting(String^ key, String^ fallback) {
    String^ path = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "config\\appsettings.ini");
    if (!File::Exists(path)) return fallback;
    array<String^>^ lines = File::ReadAllLines(path);
    for each (String ^ line in lines) {
        String^ trimmed = line->Trim();
        if (trimmed->Length == 0 || trimmed->StartsWith(";") || trimmed->StartsWith("#")) continue;
        int split = trimmed->IndexOf('=');
        if (split <= 0) continue;
        if (String::Equals(trimmed->Substring(0, split)->Trim(), key, StringComparison::OrdinalIgnoreCase))
            return trimmed->Substring(split + 1)->Trim();
    }
    return fallback;
}

OdbcConnection^ Database::OpenConnection() {
    OdbcConnectionStringBuilder^ builder = gcnew OdbcConnectionStringBuilder();
    builder["Driver"] = ReadSetting("Driver", "MariaDB ODBC 3.2 Driver");
    builder["Server"] = ReadSetting("Server", "127.0.0.1");
    builder["Port"] = ReadSetting("Port", "3306");
    builder["Database"] = ReadSetting("Database", "uarms");
    builder["UID"] = ReadSetting("User", "uarms_app");
    builder["PWD"] = ReadSetting("Password", "ChangeThisPassword!2026");
    builder["OPTION"] = "3";

    OdbcConnection^ connection = gcnew OdbcConnection(builder->ConnectionString);
    try {
        connection->Open();
        return connection;
    }
    catch (Exception^ ex) {
        delete connection;
        throw gcnew InvalidOperationException(
            "Could not connect to the XAMPP MariaDB service. Check that the service is running, the MariaDB ODBC driver is installed, "
            "and config\\appsettings.ini contains the correct connection details. Original error: " + ex->Message, ex);
    }
}

void Database::AddParameters(OdbcCommand^ command, array<Object^>^ parameters) {
    if (parameters == nullptr) return;
    for (int i = 0; i < parameters->Length; ++i) {
        Object^ value = parameters[i];
        if (value == nullptr) value = DBNull::Value;
        command->Parameters->AddWithValue(String::Concat("p", i.ToString()), value);
    }
}

DataTable^ Database::Query(String^ sql, array<Object^>^ parameters) {
    OdbcConnection^ connection = OpenConnection();
    OdbcCommand^ command = gcnew OdbcCommand(sql, connection);
    AddParameters(command, parameters);
    OdbcDataAdapter^ adapter = gcnew OdbcDataAdapter(command);
    DataTable^ table = gcnew DataTable();
    try {
        adapter->Fill(table);
    }
    finally {
        delete adapter;
        delete command;
        delete connection;
    }
    return table;
}

int Database::Execute(String^ sql, array<Object^>^ parameters) {
    OdbcConnection^ connection = OpenConnection();
    OdbcCommand^ command = gcnew OdbcCommand(sql, connection);
    AddParameters(command, parameters);
    try { return command->ExecuteNonQuery(); }
    finally { delete command; delete connection; }
}

Object^ Database::Scalar(String^ sql, array<Object^>^ parameters) {
    OdbcConnection^ connection = OpenConnection();
    OdbcCommand^ command = gcnew OdbcCommand(sql, connection);
    AddParameters(command, parameters);
    try { return command->ExecuteScalar(); }
    finally { delete command; delete connection; }
}

void Database::TestConnection() {
    Object^ result = Scalar("SELECT 1", nullptr);
    if (result == nullptr || Convert::ToInt32(result) != 1)
        throw gcnew InvalidOperationException("The database test did not return the expected result.");
}
