// named_pipe_client.c
// Build: gcc named_pipe_client.c -o named_pipe_client.exe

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
    DWORD bytesWritten = 0, bytesRead = 0;
    char buffer[BUFFER_SIZE];

    // Try to connect to the named pipe
    printf("Client: connecting to %s\n", PIPE_NAME);
    while (1)
    {
        hPipe = CreateFileA(
            PIPE_NAME,
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            OPEN_EXISTING,
            0,
            NULL);

        if (hPipe != INVALID_HANDLE_VALUE)
            break;

        if (GetLastError() != ERROR_PIPE_BUSY)
        {
            PrintLastError("Could not open pipe");
            return 1;
        }

        // Wait for pipe to become available
        if (!WaitNamedPipeA(PIPE_NAME, 5000))
        {
            PrintLastError("WaitNamedPipe timed out or failed");
            return 1;
        }
    }

    // Send a message
    const char *msg = "Hello from client";
    if (!WriteFile(hPipe, msg, (DWORD)strlen(msg), &bytesWritten, NULL))
    {
        PrintLastError("WriteFile failed");
        CloseHandle(hPipe);
        return 1;
    }
    printf("Client sent message: %s\n", msg);

    // Optionally, request server impersonation by specifying security when connecting:
    // For pipes, the server calls ImpersonateNamedPipeClient; nothing to do on client side in this simple demo.

    // Read reply from server
    if (!ReadFile(hPipe, buffer, BUFFER_SIZE - 1, &bytesRead, NULL))
    {
        PrintLastError("ReadFile failed");
        CloseHandle(hPipe);
        return 1;
    }
    buffer[bytesRead] = '\0';
    printf("Client received reply: %s\n", buffer);

    CloseHandle(hPipe);
    return 0;
}
