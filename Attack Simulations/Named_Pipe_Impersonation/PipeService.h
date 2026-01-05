#pragma once
#include <windows.h>

void ServiceMain(DWORD argc, LPTSTR *argv[]);
VOID WINAPI ServiceCtrlHandler(DWORD CtrlCode);

// int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);