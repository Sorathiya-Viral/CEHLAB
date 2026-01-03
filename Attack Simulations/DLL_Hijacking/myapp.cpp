// ===============================================================================================================
// Description  : Network Scanner v3.0 (VULNERABLE/UNSECURE) - DLL Hijacking
// Category     : Attack Simulations - DLL Hijacking
// Platform     : Windows OS
// Tools        : GCC / MinGW-w32 / MSYS2
// Developer    : Sorathiya Viral(Sileosec)
// Version      : v3.0
// Date         : 3-Jan-2026
// ===============================================================================================================

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <unordered_set>

typedef int (*ScanFunc)(const char *subnet, std::vector<std::string> *results);

bool is_valid_base(const std::string &s)
{
    int dots = 0;
    for (char c : s)
        if (c == '.')
            ++dots;
    return dots == 2;
}

int main()
{
    std::cout << "\n\n============= NETWORK SCANNER v3.0 (VULNERABLE) =============\n\n";

    std::string base;
    std::cout << "[Input] Subnet base (e.g. 192.168.1 or 10.10.1)   : ";
    std::cin >> base;
    if (!is_valid_base(base))
    {
        std::cout << "[Error] Invalid subnet base format ! Expected e.g. 192.168.1\n";
        return 1;
    }

    int start_ip = 1;
    int end_ip = 10;
    int port = 135;

    std::cout << "[Input] Start IP (number 0-254, default 1)        : ";
    if (!(std::cin >> start_ip))
    {
        start_ip = 1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "[Input] End IP (number 0-254, default 10)         : ";
    if (!(std::cin >> end_ip))
    {
        end_ip = 10;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (start_ip < 0)
        start_ip = 0;
    if (end_ip > 254)
        end_ip = 254;
    if (start_ip > end_ip)
        std::swap(start_ip, end_ip);

    std::cout << "[Input] Port to scan (1-65535, default 135)       : ";
    if (!(std::cin >> port))
    {
        port = 135;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    if (port <= 0 || port > 65535)
        port = 135;

    HMODULE hDll = LoadLibraryA("mylib.dll");
    if (!hDll)
    {
        std::cout << "\n[Error] mylib.dll missing!\n";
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
    return 0;
}
