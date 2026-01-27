// Compile as PipeService.exe - runs as LocalSystem service
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>

SERVICE_STATUS ServiceStatus;
SERVICE_STATUS_HANDLE hStatus;
#define SERVICE_NAME _T("LabPipeService")

void WINAPI ServiceMain(DWORD argc, LPTSTR *argv[])
{
    ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    hStatus = RegisterServiceCtrlHandler(SERVICE_NAME, [](DWORD) {});
    SetServiceStatus(hStatus, &ServiceStatus);

    // Read pipe name from registry (HKLM for SYSTEM access)
    HKEY hKey;
    TCHAR pipeName[MAX_PATH] = _T("\\\\.\\pipe\\AttackPipe");
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\LabPipe"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD size = sizeof(pipeName);
        RegQueryValueEx(hKey, _T("PipeName"), NULL, NULL, (LPBYTE)pipeName, &size);
        RegCloseKey(hKey);
    }

    // VULNERABLE: SYSTEM service connects as CLIENT to attacker's pipe
    HANDLE hPipe = CreateFile(pipeName, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (hPipe != INVALID_HANDLE_VALUE)
    {
        const TCHAR *msg = _T("SYSTEM connected!\n");
        DWORD written;
        WriteFile(hPipe, msg, _tcslen(msg) * sizeof(TCHAR), &written, NULL);
        CloseHandle(hPipe);
    }

    while (ServiceStatus.dwCurrentState == SERVICE_RUNNING)
        Sleep(5000);
}

int _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
    SERVICE_TABLE_ENTRY table[] = {{(LPTSTR)SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain}, {NULL, NULL}};
    StartServiceCtrlDispatcher(table);
    return 0;
}
