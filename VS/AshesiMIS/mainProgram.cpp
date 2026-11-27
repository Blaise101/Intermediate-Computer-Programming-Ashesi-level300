#include "newfrmLogin.h"

using namespace System;
using namespace System::Windows::Forms;

int main(array<String^>^ args) {
    Application::EnableVisualStyles;
    Application::SetCompatibleTextRenderingDefault(false);

    AshesiMIS::newfrmLogin frmLogin;
    frmLogin.ShowDialog();
    User^ user = frmLogin.user;

    if (user->id != 0) {
        MessageBox::Show("Successful Authentication of " + user->fName + " " + user->lName,
            "", MessageBoxButtons::OK);
    }
    else {
        MessageBox::Show("Authentication Canceled", "", MessageBoxButtons::OK);
    }
}