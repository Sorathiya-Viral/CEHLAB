// PipeServer.c
// Implements a named pipe server that impersonates connected clients to perform actions on their behalf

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

static void PrintSidString(PSID sid)
{
    LPSTR str = NULL;
    if (ConvertSidToStringSidA(sid, &str))
    {
        printf("  SID: %s\n", str);
        LocalFree(str);
    }
    else
    {
        PrintLastError("ConvertSidToStringSidA");
    }
}

static void PrintTokenInfo(HANDLE token)
{
    DWORD ret;
    TOKEN_USER *tu = NULL;
    DWORD tuLen = 0;
    if (GetTokenInformation(token, TokenUser, NULL, 0, &tuLen) || GetLastError() != ERROR_INSUFFICIENT_BUFFER)
    {
        // fall through to allocate
    }
    tu = (TOKEN_USER *)malloc(tuLen);
    if (!GetTokenInformation(token, TokenUser, tu, tuLen, &ret))
    {
        PrintLastError("GetTokenInformation(TokenUser)");
        free(tu);
        return;
    }
    PrintSidString(tu->User.Sid);

    char name[256], domain[256];
    DWORD nameLen = sizeof(name), domLen = sizeof(domain);
    SID_NAME_USE use;
    if (LookupAccountSidA(NULL, tu->User.Sid, name, &nameLen, domain, &domLen, &use))
    {
        printf("  Account: %s\\%s\n", domain, name);
    }
    else
        PrintLastError("LookupAccountSidA");

    // Token type
    TOKEN_TYPE ttype;
    DWORD size = 0;
    if (GetTokenInformation(token, TokenType, &ttype, sizeof(ttype), &size))
    {
        printf("  TokenType: %s\n", ttype == TokenPrimary ? "Primary" : "Impersonation");
    }
    // Impersonation level
    SECURITY_IMPERSONATION_LEVEL il;
    if (GetTokenInformation(token, TokenImpersonationLevel, &il, sizeof(il), &size))
    {
        const char *lev = "Unknown";
        if (il == SecurityAnonymous)
            lev = "Anonymous";
        else if (il == SecurityIdentification)
            lev = "Identification";
        else if (il == SecurityImpersonation)
            lev = "Impersonation";
        else if (il == SecurityDelegation)
            lev = "Delegation";
        printf("  ImpersonationLevel: %s\n", lev);
    }
    // Elevated?
    TOKEN_ELEVATION te;
    if (GetTokenInformation(token, TokenElevation, &te, sizeof(te), &size))
    {
        printf("  Elevated: %s\n", te.TokenIsElevated ? "Yes" : "No");
    }
    free(tu);
}

int main(void)
{
    printf("Named Pipe Server (verbose)\nCreating: %s\n", PIPE_NAME);
    HANDLE hPipe = CreateNamedPipeA(
        PIPE_NAME,
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
        1,
        BUFSIZE,
        BUFSIZE,
        0,
        NULL);
    if (hPipe == INVALID_HANDLE_VALUE)
    {
        PrintLastError("CreateNamedPipe");
        return 1;
    }

    printf("Waiting for client...\n");
    BOOL ok = ConnectNamedPipe(hPipe, NULL) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);
    if (!ok)
    {
        PrintLastError("ConnectNamedPipe");
        CloseHandle(hPipe);
        return 1;
    }
    printf("Client connected.\n");

    char buf[BUFSIZE];
    DWORD read = 0;
    if (!ReadFile(hPipe, buf, BUFSIZE - 1, &read, NULL))
    {
        PrintLastError("ReadFile");
        CloseHandle(hPipe);
        return 1;
    }
    buf[read] = 0;
    printf("Received request: \"%s\"\n", buf);

    // Before impersonation: show server process identity
    HANDLE hProcToken = NULL;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hProcToken))
    {
        printf("Server process token info:\n");
        PrintTokenInfo(hProcToken);
        CloseHandle(hProcToken);
    }
    else
        PrintLastError("OpenProcessToken");

    // Query client pipe client process id (if available)
    DWORD clientPid = 0;
    if (GetNamedPipeClientProcessId(hPipe, &clientPid))
    {
        printf("Client PID: %lu\n", (unsigned long)clientPid);
    }

    printf("Attempting ImpersonateNamedPipeClient...\n");
    if (!ImpersonateNamedPipeClient(hPipe))
    {
        PrintLastError("ImpersonateNamedPipeClient");
    }
    else
    {
        printf("Impersonation succeeded. Thread token info (impersonated):\n");
        HANDLE hThreadToken = NULL;
        if (OpenThreadToken(GetCurrentThread(), TOKEN_QUERY | TOKEN_IMPERSONATE | TOKEN_READ, TRUE, &hThreadToken))
        {
            PrintTokenInfo(hThreadToken);

            // Real-world action 1: attempt to create file in client's temp folder (use %TEMP% of server — we attempt a path based on USERPROFILE)
            char path[MAX_PATH];
            DWORD len = GetEnvironmentVariableA("USERPROFILE", path, MAX_PATH);
            if (len > 0 && len < MAX_PATH)
            {
                char filepath[MAX_PATH];
                snprintf(filepath, MAX_PATH, "%s\\impersonated_output.txt", path);
                printf("Attempting to create file as impersonated user: %s\n", filepath);
                HANDLE hf = CreateFileA(filepath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                if (hf == INVALID_HANDLE_VALUE)
                    PrintLastError("CreateFile (impersonated)");
                else
                {
                    const char *txt = "Created while server impersonated client.\r\n";
                    DWORD w;
                    WriteFile(hf, txt, (DWORD)strlen(txt), &w, NULL);
                    CloseHandle(hf);
                    printf("File created successfully as impersonated user.\n");
                }
            }
            else
            {
                printf("Could not determine USERPROFILE for client path.\n");
            }

            // Real-world action 2: attempt to read protected HKLM\\SOFTWARE key (likely allowed for many users as read)
            HKEY hKey;
            LONG lr = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ, &hKey);
            if (lr == ERROR_SUCCESS)
            {
                char val[256];
                DWORD vlen = sizeof(val);
                DWORD vtype = 0;
                if (RegQueryValueExA(hKey, "ProductName", NULL, &vtype, (LPBYTE)val, &vlen) == ERROR_SUCCESS)
                {
                    printf("Read HKLM ProductName: %s\n", val);
                }
                else
                    PrintLastError("RegQueryValueExA");
                RegCloseKey(hKey);
            }
            else
                PrintLastError("RegOpenKeyExA(HKLM...)");

            CloseHandle(hThreadToken);
        }
        else
            PrintLastError("OpenThreadToken (impersonated)");
        // Stop impersonation
        if (!RevertToSelf())
            PrintLastError("RevertToSelf");
        else
            printf("Reverted to server identity.\n");
    }

    // Send reply with structured info
    const char *reply = "Server: processed request; impersonation attempted. See server console for details.";
    DWORD written = 0;
    if (!WriteFile(hPipe, reply, (DWORD)strlen(reply), &written, NULL))
        PrintLastError("WriteFile(reply)");

    FlushFileBuffers(hPipe);
    DisconnectNamedPipe(hPipe);
    CloseHandle(hPipe);
    printf("Server done.\n");
    return 0;
}
