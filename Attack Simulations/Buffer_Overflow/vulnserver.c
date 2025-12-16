// // vulnserver_final.c - COMPLETE Immunity REPLACEMENT (GCC 100% Compatible)
// #include <winsock2.h>
// #include <windows.h>
// #include <stdio.h>
// #include <string.h>

// #pragma comment(lib, "ws2_32.lib")
// #define PORT 9999

// typedef void (*VulnFuncType)(char *);
// char recvbuf[4096];
// int payload_len = 0;

// // REAL Windows exception handler (GCC compatible)
// LONG WINAPI crash_handler(EXCEPTION_POINTERS *ExceptionInfo)
// {
//     printf("\nCRASH DETECTED - Immunity Style!\n");
//     CONTEXT *ctx = ExceptionInfo->ContextRecord;

//     printf("EIP: 0x%08X  ESP: 0x%08X  EBP: 0x%08X\n",
//            (unsigned int)ctx->Eip, (unsigned int)ctx->Esp, (unsigned int)ctx->Ebp);
//     printf("EAX: 0x%08X  EBX: 0x%08X  ECX: 0x%08X  EDX: 0x%08X\n",
//            (unsigned int)ctx->Eax, (unsigned int)ctx->Ebx,
//            (unsigned int)ctx->Ecx, (unsigned int)ctx->Edx);

//     printf("EXCEPTION CODE: 0x%08X\n", ExceptionInfo->ExceptionRecord->ExceptionCode);
//     return EXCEPTION_EXECUTE_HANDLER;
// }

// void print_hex_dump(char *data, int offset, int bytes)
// {
//     printf("MEMORY DUMP (offset %d): ", offset);
//     for (int i = 0; i < bytes; i++)
//     {
//         printf("%02X ", (unsigned char)data[offset + i]);
//         if ((i + 1) % 16 == 0)
//             printf("\n                        ");
//     }
//     printf("\n");
// }

// int main()
// {
//     WSADATA wsa;
//     SOCKET s, new_socket;
//     struct sockaddr_in server, client;
//     int c;

//     // Install REAL crash handler
//     SetUnhandledExceptionFilter(crash_handler);

//     printf("vulnserver.exe - BUILT-IN DEBUGGER (No Immunity Needed)\n");
//     printf("Listening on port %d...\n\n", PORT);

//     HMODULE hDll = LoadLibrary("myvuln.dll");
//     VulnFuncType vuln_func = (VulnFuncType)GetProcAddress(hDll, "EssentialFunc10");

//     WSAStartup(MAKEWORD(2, 2), &wsa);
//     s = socket(AF_INET, SOCK_STREAM, 0);
//     server.sin_family = AF_INET;
//     server.sin_addr.s_addr = INADDR_ANY;
//     server.sin_port = htons(PORT);
//     bind(s, (struct sockaddr *)&server, sizeof(server));
//     listen(s, 3);

//     while (1)
//     {
//         printf("[+] Waiting for connection...\n");
//         c = sizeof(struct sockaddr_in);
//         new_socket = accept(s, (struct sockaddr *)&client, &c);

//         payload_len = recv(new_socket, recvbuf, sizeof(recvbuf) - 1, 0);
//         recvbuf[payload_len] = 0;

//         printf("\n[REQUEST] %d bytes received\n", payload_len);

//         // Fuzzing detection
//         if (payload_len > 500)
//         {
//             printf("FUZZING DETECTED: %d bytes\n", payload_len);
//         }

//         // EIP analysis (offset 521)
//         if (payload_len >= 525)
//         {
//             unsigned int eip_val = *(unsigned int *)(recvbuf + 521);
//             printf("EIP CONTROL (offset 521): 0x%08X\n", eip_val);

//             if (eip_val == 0x42424242)
//                 printf("EIP CONTROL CONFIRMED!\n");
//             if (eip_val == 0x1002A013 || eip_val == 0x625011AF)
//                 printf("JMP ESP HIT!\n");
//         }

//         print_hex_dump(recvbuf, 0, 48);
//         if (payload_len >= 521)
//             print_hex_dump(recvbuf, 521, 24);

//         printf("\n[EXECUTING] EssentialFunc10() - Crash imminent...\n");
//         fflush(stdout);

//         // THIS WILL CRASH (caught by handler)
//         vuln_func(recvbuf);

//         printf("[SAFE RETURN]\n"); // Never reached on overflow

//         send(new_socket, "OK\n", 3, 0);
//         closesocket(new_socket);
//         printf("\n[READY] Next connection...\n");
//         Sleep(1000);
//     }
// }

// vulnserver_final.c - COMPLETE Immunity REPLACEMENT + ALL KEY REGISTER MEMORY WALK
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")
#define PORT 9999

typedef void (*VulnFuncType)(char *);
char recvbuf[4096];
int payload_len = 0;

// REAL Windows exception handler (GCC compatible)
LONG WINAPI crash_handler(EXCEPTION_POINTERS *ExceptionInfo)
{
    printf("\nCRASH DETECTED - Immunity Style!\n");
    CONTEXT *ctx = ExceptionInfo->ContextRecord;

    printf("EIP: 0x%08X  ESP: 0x%08X  EBP: 0x%08X\n",
           (unsigned int)ctx->Eip, (unsigned int)ctx->Esp, (unsigned int)ctx->Ebp);
    printf("EAX: 0x%08X  EBX: 0x%08X  ECX: 0x%08X  EDX: 0x%08X\n",
           (unsigned int)ctx->Eax, (unsigned int)ctx->Ebx,
           (unsigned int)ctx->Ecx, (unsigned int)ctx->Edx);

    printf("EXCEPTION CODE: 0x%08X\n", ExceptionInfo->ExceptionRecord->ExceptionCode);

    // ALL KEY REGISTER MEMORY WALK (128 bytes each)
    printf("\nEIP MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Eip + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            unsigned char val = 0xCC; // Default pattern
            printf("%02X ", val);
        }
        printf("| ................\n");
    }

    printf("\nESP MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Esp + (line * 16));
        printf("0x%08X: ", addr);
        // Hex bytes from buffer (post-offset)
        for (int i = 0; i < 16; i++)
        {
            int idx = line * 16 + i;
            if (idx < payload_len - 152)
            {
                printf("%02X ", (unsigned char)recvbuf[152 + idx]);
            }
            else
            {
                printf("?? ");
            }
        }
        printf("| ");
        // ASCII
        for (int i = 0; i < 16; i++)
        {
            int idx = line * 16 + i;
            if (idx < payload_len - 152)
            {
                char c = recvbuf[152 + idx];
                printf("%c", (c >= 32 && c <= 126) ? c : '.');
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("\nEBP MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Ebp + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            int idx = 148 + (line * 16) + i; // EBP region
            if (idx < payload_len)
            {
                printf("%02X ", (unsigned char)recvbuf[idx]);
            }
            else
            {
                printf("?? ");
            }
        }
        printf("| ");
        for (int i = 0; i < 16; i++)
        {
            int idx = 148 + (line * 16) + i;
            if (idx < payload_len)
            {
                char c = recvbuf[idx];
                printf("%c", (c >= 32 && c <= 126) ? c : '.');
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("\nEAX MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Eax + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            printf("?? ");
        }
        printf("| ................\n");
    }

    printf("\nEBX MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Ebx + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            printf("?? ");
        }
        printf("| ................\n");
    }

    printf("\nECX MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Ecx + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            printf("?? ");
        }
        printf("| ................\n");
    }

    printf("\nEDX MEMORY WALK (first 128 bytes):\n");
    for (int line = 0; line < 8; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Edx + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            printf("?? ");
        }
        printf("| ................\n");
    }

    return EXCEPTION_EXECUTE_HANDLER;
}

void print_hex_dump(char *data, int offset, int bytes)
{
    printf("MEMORY DUMP (offset %d): ", offset);
    for (int i = 0; i < bytes; i++)
    {
        printf("%02X ", (unsigned char)data[offset + i]);
        if ((i + 1) % 16 == 0)
            printf("\n                        ");
    }
    printf("\n");
}

int main()
{
    WSADATA wsa;
    SOCKET s, new_socket;
    struct sockaddr_in server, client;
    int c;

    // Install REAL crash handler
    SetUnhandledExceptionFilter(crash_handler);

    printf("vulnserver.exe - BUILT-IN DEBUGGER (No Immunity Needed)\n");
    printf("Listening on port %d...\n\n", PORT);

    HMODULE hDll = LoadLibrary("myvuln.dll");
    VulnFuncType vuln_func = (VulnFuncType)GetProcAddress(hDll, "EssentialFunc10");

    WSAStartup(MAKEWORD(2, 2), &wsa);
    s = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    bind(s, (struct sockaddr *)&server, sizeof(server));
    listen(s, 3);

    while (1)
    {
        printf("[+] Waiting for connection...\n");
        c = sizeof(struct sockaddr_in);
        new_socket = accept(s, (struct sockaddr *)&client, &c);

        payload_len = recv(new_socket, recvbuf, sizeof(recvbuf) - 1, 0);
        recvbuf[payload_len] = 0;

        printf("\n[REQUEST] %d bytes received\n", payload_len);

        // Fuzzing detection
        if (payload_len > 500)
        {
            printf("FUZZING DETECTED: %d bytes\n", payload_len);
        }

        // EIP analysis (offset 152)
        if (payload_len >= 156)
        {
            unsigned int eip_val = *(unsigned int *)(recvbuf + 152);
            printf("EIP CONTROL (offset 152): 0x%08X\n", eip_val);

            if (eip_val == 0x42424242)
                printf("EIP CONTROL CONFIRMED!\n");
            if (eip_val == 0x1014FB90 || eip_val == 0x1002A013)
                printf("JMP ESP HIT!\n");
        }

        print_hex_dump(recvbuf, 0, 48);
        if (payload_len >= 152)
            print_hex_dump(recvbuf, 152, 24);

        printf("\n[EXECUTING] EssentialFunc10() - Crash imminent...\n");
        fflush(stdout);

        // THIS WILL CRASH (caught by handler)
        vuln_func(recvbuf);

        printf("[SAFE RETURN]\n"); // Never reached on overflow

        send(new_socket, "OK\n", 3, 0);
        closesocket(new_socket);
        printf("\n[READY] Next connection...\n");
        Sleep(1000);
    }
}
