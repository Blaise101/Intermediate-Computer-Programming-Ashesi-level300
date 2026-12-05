#pragma once
using namespace System;
using namespace System::Data;
using namespace System::Data::Odbc;

namespace UARMS {
    public ref class Database abstract sealed {
    private:
        static String^ ReadSetting(String^ key, String^ fallback);
        static void AddParameters(OdbcCommand^ command, array<Object^>^ parameters);
    public:
        static OdbcConnection^ OpenConnection();
        static DataTable^ Query(String^ sql, array<Object^>^ parameters);
        static int Execute(String^ sql, array<Object^>^ parameters);
        static Object^ Scalar(String^ sql, array<Object^>^ parameters);
        static void TestConnection();
    };
}
