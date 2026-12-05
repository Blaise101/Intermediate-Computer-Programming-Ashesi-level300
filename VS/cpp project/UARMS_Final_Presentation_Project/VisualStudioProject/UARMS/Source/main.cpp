#include <Windows.h>
#include "..\Include\UARMS\Forms.h"

using namespace System;
using namespace System::Windows::Forms;

// Windows GUI applications use wWinMain when the linker subsystem is Windows.
// Keeping this as a GUI entry point avoids opening an unnecessary console window.
[STAThreadAttribute]
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew UARMS::LoginForm());
    return 0;
}
