// PipeClient.c
// Connects to the named pipe server and sends a request to perform actions that require impersonation

#include <windows.h>
#include <stdio.h>
#include <sddl.h>

#define PIPE_NAME "\\\\.\\pipe\\DemoImpersonationPipe"
#define BUFSIZE 1024

static void PrintLastError(const char *msg)
{
    DWORD e = GetLastError();
    LPVOID buf = NULL;
    FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                   NULL, e, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&buf, 0, NULL);
    fprintf(stderr, "%s: %s (code %lu)\n", msg, buf ? (char *)buf : "Unknown", e);
    if (buf)
        LocalFree(buf);
}

int main(void)
{
    printf("Client: connecting to %s\n", PIPE_NAME);
    HANDLE hPipe;
    while (1)
    {
        hPipe = CreateFileA(PIPE_NAME, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
        if (hPipe != INVALID_HANDLE_VALUE)
            break;
        if (GetLastError() != ERROR_PIPE_BUSY)
        {
            PrintLastError("CreateFile");
            return 1;
        }
        if (!WaitNamedPipeA(PIPE_NAME, 5000))
        {
            PrintLastError("WaitNamedPipe");
            return 1;
        }
    }
    printf("Connected to server.\n");

    // Print client identity info
    HANDLE ht = GetCurrentThread();
    HANDLE tok = NULL;
    if (OpenThreadToken(ht, TOKEN_QUERY, TRUE, &tok) || OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok))
    {
        DWORD ret;
        TOKEN_USER *tu = NULL;
        DWORD len = 0;
        GetTokenInformation(tok, TokenUser, NULL, 0, &len);
        tu = (TOKEN_USER *)malloc(len);
        if (GetTokenInformation(tok, TokenUser, tu, len, &ret))
        {
            LPSTR sidstr = NULL;
            ConvertSidToStringSidA(tu->User.Sid, &sidstr);
            printf("Client identity SID: %s\n", sidstr ? sidstr : "(?)");
            LocalFree(sidstr);
            char name[256], dom[256];
            DWORD nl = sizeof(name), dl = sizeof(dom);
            SID_NAME_USE use;
            if (LookupAccountSidA(NULL, tu->User.Sid, name, &nl, dom, &dl, &use))
                printf("Client account: %s\\%s\n", dom, name);
        }
        free(tu);
        CloseHandle(tok);
    }
    else
        PrintLastError("OpenThreadToken/OpenProcessToken (client)");

    // Compose request: do both create file and read registry
    const char *req = "ACTION: create_file_and_read_registry";
    DWORD written = 0;
    if (!WriteFile(hPipe, req, (DWORD)strlen(req), &written, NULL))
    {
        PrintLastError("WriteFile");
        CloseHandle(hPipe);
        return 1;
    }
    printf("Sent request: %s\n", req);

    char buf[BUFSIZE];
    DWORD read = 0;
    if (!ReadFile(hPipe, buf, BUFSIZE - 1, &read, NULL))
    {
        PrintLastError("ReadFile");
        CloseHandle(hPipe);
        return 1;
    }
    buf[read] = 0;
    printf("Server reply: %s\n", buf);

    CloseHandle(hPipe);
    return 0;
}
