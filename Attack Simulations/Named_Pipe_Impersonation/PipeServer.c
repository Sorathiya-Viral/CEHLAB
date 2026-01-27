// named_pipe_server.c
// Build: gcc named_pipe_server.c -o named_pipe_server.exe -lws2_32

#include <windows.h>
#include <stdio.h>

#define PIPE_NAME "\\\\.\\pipe\\DemoImpersonationPipe"
#define BUFFER_SIZE 512

void PrintLastError(const char *msg)
{
    DWORD e = GetLastError();
    LPVOID lpMsgBuf;
    FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                   NULL, e, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&lpMsgBuf, 0, NULL);
    fprintf(stderr, "%s: %s (code %lu)\n", msg, (LPSTR)lpMsgBuf, e);
    LocalFree(lpMsgBuf);
}

int main(void)
{
    HANDLE hPipe = INVALID_HANDLE_VALUE;
    BOOL connected = FALSE;
    char buffer[BUFFER_SIZE];
    DWORD bytesRead = 0, bytesWritten = 0;
    SECURITY_ATTRIBUTES sa = {0};

    printf("Named Pipe Server: creating pipe %s\n", PIPE_NAME);

    // Create a pipe that allows impersonation by client
    hPipe = CreateNamedPipeA(
        PIPE_NAME,
        PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE, // read/write
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
        1,           // max instances
        BUFFER_SIZE, // out buffer size
        BUFFER_SIZE, // in buffer size
        0,           // default timeout
        NULL         // default security attributes (allow clients to connect)
    );

    if (hPipe == INVALID_HANDLE_VALUE)
    {
        PrintLastError("CreateNamedPipe failed");
        return 1;
    }

    printf("Waiting for client to connect...\n");
    connected = ConnectNamedPipe(hPipe, NULL) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);
    if (!connected)
    {
        PrintLastError("ConnectNamedPipe failed");
        CloseHandle(hPipe);
        return 1;
    }

    printf("Client connected. Reading message...\n");
    if (!ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &bytesRead, NULL))
    {
        PrintLastError("ReadFile failed");
        DisconnectNamedPipe(hPipe);
        CloseHandle(hPipe);
        return 1;
    }
    buffer[bytesRead] = '\0';
    printf("Received from client: %s\n", buffer);

    // Demonstrate impersonation
    printf("Attempting to impersonate client...\n");
    if (!ImpersonateNamedPipeClient(hPipe))
    {
        PrintLastError("ImpersonateNamedPipeClient failed");
    }
    else
    {
        // Now we are impersonating the client's token. Query token information to show identity.
        HANDLE hToken = NULL;
        if (OpenThreadToken(GetCurrentThread(), TOKEN_QUERY, TRUE, &hToken))
        {
            CHAR name[256];
            CHAR domain[256];
            DWORD nameLen = sizeof(name), domainLen = sizeof(domain);
            SID_NAME_USE sidType;
            BYTE sidBuffer[SECURITY_MAX_SID_SIZE];
            DWORD sidSize = sizeof(sidBuffer);

            // Get token user SID
            TOKEN_USER *tu = (TOKEN_USER *)malloc(1024);
            DWORD retLen = 0;
            if (GetTokenInformation(hToken, TokenUser, tu, 1024, &retLen))
            {
                if (LookupAccountSidA(NULL, tu->User.Sid, name, &nameLen, domain, &domainLen, &sidType))
                {
                    printf("Impersonated identity: %s\\%s\n", domain, name);
                }
                else
                {
                    PrintLastError("LookupAccountSidA failed");
                }
            }
            else
            {
                PrintLastError("GetTokenInformation failed");
            }
            free(tu);
            CloseHandle(hToken);
        }
        else
        {
            PrintLastError("OpenThreadToken failed while impersonating");
        }

        // Example action as impersonated user:
        // Attempt to open a file in a path that might be restricted. We'll just demonstrate creating a file in current dir.
        HANDLE hFile = CreateFileA("impersonation_test.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            PrintLastError("CreateFile under impersonation failed");
        }
        else
        {
            const char *text = "File created while impersonating client.\r\n";
            DWORD written;
            WriteFile(hFile, text, (DWORD)strlen(text), &written, NULL);
            CloseHandle(hFile);
            printf("Created file 'impersonation_test.txt' while impersonating.\n");
        }

        // Revert to self
        if (!RevertToSelf())
        {
            PrintLastError("RevertToSelf failed");
        }
        else
        {
            printf("Reverted to server identity.\n");
        }
    }

    // Send reply to client
    const char *reply = "Server processed message (and attempted impersonation).";
    if (!WriteFile(hPipe, reply, (DWORD)strlen(reply), &bytesWritten, NULL))
    {
        PrintLastError("WriteFile failed");
    }
    else
    {
        printf("Sent reply to client.\n");
    }

    // Clean up
    FlushFileBuffers(hPipe);
    DisconnectNamedPipe(hPipe);
    CloseHandle(hPipe);
    printf("Server exiting.\n");
    return 0;
}
