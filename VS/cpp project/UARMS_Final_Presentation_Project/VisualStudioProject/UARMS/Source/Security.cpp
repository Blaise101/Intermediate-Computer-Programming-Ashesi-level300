#include "..\Include\UARMS\Security.h"
using namespace UARMS;
using namespace System::Security::Cryptography;

String^ PasswordSecurity::CreateSalt() {
    array<Byte>^ salt = gcnew array<Byte>(16);
    RNGCryptoServiceProvider^ generator = gcnew RNGCryptoServiceProvider();
    try { generator->GetBytes(salt); }
    finally { delete generator; }
    return Convert::ToBase64String(salt);
}

String^ PasswordSecurity::HashPassword(String^ password, String^ saltBase64) {
    if (String::IsNullOrWhiteSpace(password))
        throw gcnew ArgumentException("Password cannot be empty.");
    array<Byte>^ salt = Convert::FromBase64String(saltBase64);
    Rfc2898DeriveBytes^ derive = gcnew Rfc2898DeriveBytes(password, salt, 150000);
    try { return Convert::ToBase64String(derive->GetBytes(32)); }
    finally { delete derive; }
}

bool PasswordSecurity::VerifyPassword(String^ password, String^ saltBase64, String^ expectedHash) {
    String^ actual = HashPassword(password, saltBase64);
    if (actual == nullptr || expectedHash == nullptr || actual->Length != expectedHash->Length) return false;
    int difference = 0;
    for (int i = 0; i < actual->Length; ++i) difference |= actual[i] ^ expectedHash[i];
    return difference == 0;
}
