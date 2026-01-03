// ===============================================================================================================
// Description  : Original DLL for Network Scanner v3.1 - DLL Hijacking Protected
// Category     : Attack Simulations - DLL Hijacking
// Platform     : Windows OS
// Tools        : GCC / MinGW-w32 / MSYS2
// Developer    : Sorathiya Viral(Sileosec)
// Version      : v2.0
// Date         : 3-Jan-2026
// ===============================================================================================================

#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

#pragma comment(lib, "ws2_32.lib")

// Configurable: max concurrent connect attempts
static const int MAX_CONCURRENT = 20;
static const int CONNECT_TIMEOUT_MS = 500; // per-connection timeout

bool nonblocking_connect(const char *ip, unsigned short port, int timeout_ms)
{
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET)
        return false;

    // set non-blocking
    u_long mode = 1;
    ioctlsocket(s, FIONBIO, &mode);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);

    int ret = connect(s, (sockaddr *)&addr, sizeof(addr));
    if (ret == 0)
    {
        // immediate connect
        closesocket(s);
        return true;
    }

    int lastError = WSAGetLastError();
    if (lastError != WSAEWOULDBLOCK && lastError != WSAEINPROGRESS)
    {
        closesocket(s);
        return false; // immediate failure (likely refused)
    }

    fd_set wfds;
    FD_ZERO(&wfds);
    FD_SET(s, &wfds);

    timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;

    ret = select(0, nullptr, &wfds, nullptr, &tv);
    if (ret <= 0)
    {
        // timeout or select error
        closesocket(s);
        return false;
    }

    // check socket error
    int so_error = 0;
    int optlen = sizeof(so_error);
    getsockopt(s, SOL_SOCKET, SO_ERROR, (char *)&so_error, &optlen);
    closesocket(s);
    return so_error == 0;
}

// Thread-pool worker scanning items
struct Task
{
    std::string ip;
    unsigned short port;
};

class Scanner
{
public:
    Scanner(int threads, int timeout_ms) : timeout(timeout_ms), stop(false)
    {
        for (int i = 0; i < threads; ++i)
        {
            workers.emplace_back([this]
                                 { this->worker_thread(); });
        }
    }
    ~Scanner()
    {
        {
            std::unique_lock<std::mutex> lk(mtx);
            stop = true;
            cv.notify_all();
        }
        for (auto &t : workers)
            if (t.joinable())
                t.join();
    }

    void push(const Task &t)
    {
        std::unique_lock<std::mutex> lk(mtx);
        q.push(t);
        cv.notify_one();
    }

    // returns when queue empty and workers finished tasks
    void wait_empty()
    {
        std::unique_lock<std::mutex> lk(done_mtx);
        done_cv.wait(lk, [this]
                     { return q.empty() && (active == 0); });
    }

    // collect results
    std::vector<std::string> results;

private:
    std::vector<std::thread> workers;
    std::queue<Task> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool stop;

    std::mutex done_mtx;
    std::condition_variable done_cv;
    int active = 0;
    int timeout;

    void worker_thread()
    {
        while (true)
        {
            Task task;
            {
                std::unique_lock<std::mutex> lk(mtx);
                cv.wait(lk, [this]
                        { return stop || !q.empty(); });
                if (stop && q.empty())
                    return;
                task = q.front();
                q.pop();
                {
                    std::unique_lock<std::mutex> dl(done_mtx);
                    ++active;
                }
            }

            bool ok = nonblocking_connect(task.ip.c_str(), task.port, timeout);
            if (ok)
            {
                std::unique_lock<std::mutex> lk(mtx);
                results.push_back(task.ip);
            }

            {
                std::unique_lock<std::mutex> dl(done_mtx);
                --active;
                if (q.empty() && active == 0)
                    done_cv.notify_one();
            }
        }
    }
};

extern "C" __declspec(dllexport) int ScanNetwork(const char *subnet, std::vector<std::string> *results_out)
{
    if (!subnet || !results_out)
        return -1;

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
        return -1;

    // parse "base;start;end;port" same as before
    char buf[128];
    strncpy(buf, subnet, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    char *tok = strtok(buf, ";");
    if (!tok)
    {
        WSACleanup();
        return 0;
    }
    std::string base = tok;

    int start_ip = 1, end_ip = 254, port = 135;
    tok = strtok(nullptr, ";");
    if (tok)
        start_ip = atoi(tok);
    tok = strtok(nullptr, ";");
    if (tok)
        end_ip = atoi(tok);
    tok = strtok(nullptr, ";");
    if (tok)
        port = atoi(tok);

    if (start_ip < 0)
        start_ip = 0;
    if (end_ip > 254)
        end_ip = 254;
    if (start_ip > end_ip)
        std::swap(start_ip, end_ip);
    if (port <= 0 || port > 65535)
        port = 135;

    printf("\n[SCAN] Fast concurrent scan %s.%d-%d port %d using up to %d threads\n\n",
           base.c_str(), start_ip, end_ip, port, MAX_CONCURRENT);

    Scanner scanner(MAX_CONCURRENT, CONNECT_TIMEOUT_MS);

    for (int i = start_ip; i <= end_ip; ++i)
    {
        char ipbuf[64];
        snprintf(ipbuf, sizeof(ipbuf), "%s.%d", base.c_str(), i);
        Task t;
        t.ip = ipbuf;
        t.port = (unsigned short)port;
        scanner.push(t);
    }

    // wait for completion
    scanner.wait_empty();

    // move results out
    *results_out = std::move(scanner.results);

    WSACleanup();
    return (int)results_out->size();
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    return TRUE;
}
