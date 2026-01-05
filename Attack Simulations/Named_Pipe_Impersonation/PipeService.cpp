#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>

// FORWARD DECLARATION ← THIS WAS MISSING
VOID WINAPI ServiceCtrlHandler(DWORD);

SERVICE_STATUS ServiceStatus;
SERVICE_STATUS_HANDLE hStatus;

#define SERVICE_NAME _T("LabPipeService")

void WINAPI ServiceMain(DWORD argc, LPTSTR *argv[])
{
    ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;

    hStatus = RegisterServiceCtrlHandler(SERVICE_NAME, ServiceCtrlHandler);
    if (!hStatus)
        return;

    // Read config from HKCU (attacker sets as low-priv user)
    HKEY hKey;
    TCHAR logPath[MAX_PATH] = _T("C:\\log.txt");
    DWORD size = sizeof(logPath);

    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("Software\\LabPipeService"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        RegQueryValueEx(hKey, _T("LogPath"), NULL, NULL, (LPBYTE)logPath, &size);
        RegCloseKey(hKey);
    }

    // Vulnerable: CreateFile on user-controlled path → becomes pipe client!
    HANDLE hFile = CreateFile(logPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        const TCHAR *msg = _T("Hello from SYSTEM service!\n");
        DWORD written;
        WriteFile(hFile, msg, _tcslen(msg) * sizeof(TCHAR), &written, NULL);
        CloseHandle(hFile);
    }

    SetServiceStatus(hStatus, &ServiceStatus);
}

VOID WINAPI ServiceCtrlHandler(DWORD CtrlCode)
{
    switch (CtrlCode)
    {
    case SERVICE_CONTROL_STOP:
    case SERVICE_CONTROL_SHUTDOWN:
        ServiceStatus.dwCurrentState = SERVICE_STOP_PENDING;
        SetServiceStatus(hStatus, &ServiceStatus);
        ServiceStatus.dwCurrentState = SERVICE_STOPPED;
        break;
    case SERVICE_CONTROL_INTERROGATE:
        break;
    }
    SetServiceStatus(hStatus, &ServiceStatus);
}

int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
    SERVICE_TABLE_ENTRY ServiceTable[] = {
        {(LPTSTR)SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain},
        {NULL, NULL}};
    StartServiceCtrlDispatcher(ServiceTable);
    return 0;
}