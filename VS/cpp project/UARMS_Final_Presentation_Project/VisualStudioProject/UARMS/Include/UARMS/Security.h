#pragma once
using namespace System;
namespace UARMS {
    public ref class PasswordSecurity abstract sealed {
    public:
        static String^ CreateSalt();
        static String^ HashPassword(String^ password, String^ saltBase64);
        static bool VerifyPassword(String^ password, String^ saltBase64, String^ expectedHash);
    };
}
