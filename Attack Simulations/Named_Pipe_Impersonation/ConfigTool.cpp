// Run as admin: ConfigTool.exe \\.\pipe\AttackPipe
#include <windows.h>
int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;
    HKEY hKey;
    RegCreateKeyEx(HKEY_LOCAL_MACHINE, L"SOFTWARE\\LabPipe", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL);
    RegSetValueExA(hKey, "PipeName", 0, REG_SZ, (BYTE *)argv[1], strlen(argv[1]) + 1);
    RegCloseKey(hKey);
    return 0;
}
