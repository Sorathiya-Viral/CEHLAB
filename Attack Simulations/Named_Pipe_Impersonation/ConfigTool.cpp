#include <windows.h>
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::wcout << L"Usage: ConfigTool.exe <logpath>\n";
        return 1;
    }

    std::wstring path = std::wstring(argv[1], argv[1] + strlen(argv[1]));
    HKEY hKey;
    RegCreateKeyExW(HKEY_LOCAL_MACHINE, L"Software\\LabPipeService", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL);
    RegSetValueExW(hKey, L"LogPath", 0, REG_SZ, (BYTE *)path.c_str(), (path.length() + 1) * sizeof(wchar_t));
    RegCloseKey(hKey);
    std::wcout << L"LogPath set to: " << path << L"\n";
    return 0;
}
