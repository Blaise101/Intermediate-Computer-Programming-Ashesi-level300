# Visual Studio linker fix: unresolved WinMain

The UARMS project is configured as a Windows GUI application (`/SUBSYSTEM:WINDOWS`).
Its startup source must therefore define `WinMain` or `wWinMain`, not the console
entry point `main`.

The project startup file has been corrected at:

`VisualStudioProject/UARMS/Source/main.cpp`

The updated source uses `wWinMain` and keeps the Windows GUI subsystem. This avoids
opening an extra console window when launching the application.

After replacing the project with this version:

1. Close Visual Studio.
2. Extract this ZIP into a new folder (do not merge with an old extracted copy).
3. Open `VisualStudioProject/UARMS.sln`.
4. Select `Debug` and `x64`.
5. Select **Build > Rebuild Solution**.

Warnings about unused `sender` and `e` event-handler parameters are not linker errors.
They can be cleaned up later; they do not cause the unresolved `WinMain` failure.
