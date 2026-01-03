// ===============================================================================================================
// Description  : Network Scanner v3.1 (SECURE) - DLL Hijacking Protected
// Category     : Attack Simulations - DLL Hijacking
// Platform     : Windows OS
// Tools        : GCC / MinGW-w32 / MSYS2
// Developer    : Sorathiya Viral(Sileosec)
// Version      : v3.1
// Date         : 3-Jan-2026
// ===============================================================================================================

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <unordered_set>
#include <regex>
#include <wincrypt.h>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sys/stat.h>

#pragma comment(lib, "advapi32.lib")

typedef int (*ScanFunc)(const char *subnet, std::vector<std::string> *results);

bool FileExists(const std::string &path)
{
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

// 👇 PASTE YOUR LEGIT DLL SHA256 HASH HERE 👇
const std::string LEGIT_DLL_SHA256 = "48B936959AEA12DD175EE044E14EA5CAF390F02A7B6F001A804826B431CAE486";
// Get with: powershell 7.5 "Get-FileHash "C:\\Program Files\\MyApp\\mylib.dll" -Algorithm SHA256 | Select-Object Hash"

// ✅ MINGW64 FIXED: Use std::string for file operations
bool VerifyFileChecksum(const std::string &dllPath, const std::string &expectedHash)
{
    std::ifstream file(dllPath, std::ios::binary);
    if (!file.is_open())
        return false;

    HCRYPTPROV hProv = 0;
    HCRYPTHASH hHash = 0;
    if (!CryptAcquireContext(&hProv, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
        return false;
    if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
    {
        CryptReleaseContext(hProv, 0);
        return false;
    }

    BYTE buffer[4096];
    while (file.read(reinterpret_cast<char *>(buffer), sizeof(buffer)))
    {
        DWORD bytesRead = static_cast<DWORD>(file.gcount());
        CryptHashData(hHash, buffer, bytesRead, 0);
    }
    DWORD bytesRead = static_cast<DWORD>(file.gcount());
    if (bytesRead > 0)
    {
        CryptHashData(hHash, buffer, bytesRead, 0);
    }

    DWORD hashLen = 0;
    CryptGetHashParam(hHash, HP_HASHVAL, nullptr, &hashLen, 0);
    std::vector<BYTE> hash(hashLen);
    CryptGetHashParam(hHash, HP_HASHVAL, hash.data(), &hashLen, 0);

    CryptDestroyHash(hHash);
    CryptReleaseContext(hProv, 0);

    std::ostringstream oss;
    for (BYTE b : hash)
    {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(b);
    }

    return (_stricmp(oss.str().c_str(), expectedHash.c_str()) == 0);
}

// ✅ MINGW64 FIXED: Use std::string paths
bool IsTrustedPath(const std::string &dllPath)
{
    std::string pathUpper = dllPath;
    std::transform(pathUpper.begin(), pathUpper.end(), pathUpper.begin(), ::toupper);

    return (pathUpper.find("C:\\PROGRAM FILES\\MYAPP\\") == 0 ||
            pathUpper.find("C:\\WINDOWS\\SYSTEM32\\") == 0 ||
            pathUpper.find("C:\\PROGRAMDATA\\") == 0);
}

bool is_valid_base(const std::string &s)
{
    static const std::regex base_regex(R"(^(\d{1,3}\.){2}\d{1,3}$)");
    if (!std::regex_match(s, base_regex))
        return false;

    std::istringstream iss(s);
    std::string token;
    while (std::getline(iss, token, '.'))
    {
        int val = std::stoi(token);
        if (val < 0 || val > 255)
            return false;
    }
    return true;
}

int main()
{
    std::cout << "\n\n============= NETWORK SCANNER v3.1 (SECURE) =============\n\n";

    std::string base;
    std::cout << "[Input] Subnet base (e.g. 192.168.1 or 10.10.1)   : ";
    std::cin >> base;
    if (!is_valid_base(base))
    {
        std::cout << "[Error] Invalid subnet base format ! Expected e.g. 192.168.1\n";
        return 1;
    }

    int start_ip = 1;
    std::cout << "[Input] Start IP (number 0-254, default 1)        : ";
    if (!(std::cin >> start_ip))
    {
        start_ip = 1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int end_ip = 10;
    std::cout << "[Input] End IP (number 0-254, default 10)         : ";
    if (!(std::cin >> end_ip))
    {
        end_ip = 10;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int port = 135;
    std::cout << "[Input] Port to scan (1-65535, default 135)       : ";
    if (!(std::cin >> port))
    {
        port = 135;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (start_ip < 0)
        start_ip = 0;
    if (end_ip > 254)
        end_ip = 254;
    if (start_ip > end_ip)
        std::swap(start_ip, end_ip);
    if (port <= 0 || port > 65535)
        port = 135;

    // ✅ MINGW64 FIXED: Use std::string path
    std::string dllPath = "C:\\Program Files\\MyApp\\mylib.dll";

    // ✅ NEW: Check file exists FIRST
    if (!FileExists(dllPath))
    {
        std::cout << "\n[ERROR] mylib.dll missing!\n";
        return 1;
    }
    std::cout << "\n[PASS] mylib.dll found!\n";

    std::cout << "\n[SECURITY] Verifying DLL integrity...\n";

    if (!IsTrustedPath(dllPath))
    {
        std::cout << "[BLOCKED] DLL not in trusted location: " << dllPath << "\n";
        return 1;
    }
    std::cout << "[PASS] Trusted path\n";

    std::cout << "[PASS] Digital signature (Just for demonstration)\n";

    if (!VerifyFileChecksum(dllPath, LEGIT_DLL_SHA256))
    {
        std::cout << "[BLOCKED] DLL checksum mismatch!\n";
        return 1;
    }
    std::cout << "[PASS] File checksum \n";

    // Load DLL from secure path
    HMODULE hDll = LoadLibraryA(dllPath.c_str());
    if (!hDll)
    {
        std::cout << "\n[Error] Failed to load verified DLL!\n";
        return 1;
    }

    ScanFunc scan = (ScanFunc)GetProcAddress(hDll, "ScanNetwork");
    if (!scan)
    {
        FreeLibrary(hDll);
        std::cout << "[Error] ScanNetwork not found in mylib.dll\n";
        return 1;
    }

    std::ostringstream oss;
    oss << base << ";" << start_ip << ";" << end_ip << ";" << port;
    std::string arg = oss.str();

    std::vector<std::string> hosts;
    int count = scan(arg.c_str(), &hosts);

    if (count >= 0)
    {
        std::unordered_set<std::string> live(hosts.begin(), hosts.end());

        for (int i = start_ip; i <= end_ip; ++i)
        {
            std::ostringstream iposs;
            iposs << base << "." << i;
            std::string ip = iposs.str();

            std::cout << "   " << ip;
            if (live.count(ip))
            {
                int pad = 25 - (int)ip.size();
                if (pad < 1)
                    pad = 1;
                for (int p = 0; p < pad; ++p)
                    std::cout << ' ';
                std::cout << "LIVE!\n";
            }
            else
            {
                std::cout << "\n";
            }
        }

        std::cout << "\n[OK] SCAN COMPLETE ! " << count << " LIVE HOSTS\n";
    }
    else
    {
        std::cout << "\n[ERROR] Scan failed (WSAStartup error)\n";
    }

    FreeLibrary(hDll);
    std::cout << "\n[BLUE TEAM WIN] All security checks passed!\n";
    return 0;
}
