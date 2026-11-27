#include "newfrmLogin.h"
#include "frmMain.h"
#include "user.h"

using namespace System;
using namespace System::Windows::Forms;

int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    AshesiMIS::newfrmLogin frmLogin;

    frmLogin.ShowDialog();
    User^ user = frmLogin.user;

    if (user->id != 0) {
        AshesiMIS::frmMain frmmain(user);
        Application::Run(% frmmain);
    }
    else {
        MessageBox::Show("Authentication Canceled", "", MessageBoxButtons::OK);
    }
}