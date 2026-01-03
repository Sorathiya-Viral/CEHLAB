// ===============================================================================================================
// Description : vulnserver.c - Vulnerable server with built-in crash analysis for buffer overflow labs
//               Listens on TCP port 9999, loads myvuln.dll, and calls EssentialFunc10() with received data
//               On crash, prints register/memory state and attempts automatic EIP offset detection
//
// Category     : Attack Simulations - Buffer Overflow
// Platform     : Windows OS
// Tools        : GCC / MinGW-w32 / MSYS2
// Developer    : Sorathiya Viral(Sileosec)
// Version      : v2.0 ( Immunity Debugger Free Edition compatible )
// Date         : 3-Jan-2026
// ===============================================================================================================

#include <winsock2.h>
#include <windows.h>
#include <psapi.h> // EnumProcessModules / GetModuleInformation
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "psapi.lib")

#define PORT 9999
#define RECVBUF_SIZE 4096
#define SAFE_INPUT 140

// Configurable variables (updated after discovery)
int OFF_EBP = 0;             // set after lab discovery (e.g. 148)
int OFF_EIP = 0;             // set after lab discovery (e.g. 152)
int PRINT_RUNTIME_FINDS = 1; // Print Runtime Values
int REAL_PAYLOAD_SIZE = 0;   // Track REAL payload before crash

typedef void (*VulnFuncType)(char *);

char recvbuf[RECVBUF_SIZE];
int payload_len = 0;

// Helper: print hex buffer safely
void safe_hexdump(const char *label, char *data, int offset, int bytes)
{
    printf("%s (offset %d, len %d):\n", label, offset, payload_len);
    for (int i = 0; i < bytes; i++)
    {
        int idx = offset + i;
        if (idx < payload_len)
            printf("%02X ", (unsigned char)data[idx]);
        else
            printf(".. ");
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
    printf("\n");
}

// Collect all offsets where a 4-byte little-endian value appears in the buffer.
// Returns the number of hits; fills offsets[] with up to max_offsets indices.
int find_all_u32_offsets(char *buf, int buflen, unsigned int val,
                         int *offsets, int max_offsets)
{
    if (buflen < 4)
        return 0;

    unsigned char pattern[4];
    pattern[0] = (unsigned char)(val & 0xFF);
    pattern[1] = (unsigned char)((val >> 8) & 0xFF);
    pattern[2] = (unsigned char)((val >> 16) & 0xFF);
    pattern[3] = (unsigned char)((val >> 24) & 0xFF);

    int count = 0;
    for (int i = 0; i <= buflen - 4; i++)
    {
        if ((unsigned char)buf[i] == pattern[0] &&
            (unsigned char)buf[i + 1] == pattern[1] &&
            (unsigned char)buf[i + 2] == pattern[2] &&
            (unsigned char)buf[i + 3] == pattern[3])
        {
            if (count < max_offsets)
                offsets[count] = i;
            count++;
        }
    }
    return count;
}

// Scan a loaded module for a byte pattern (simple brute force). Returns count and prints addresses.
int scan_module_for_bytes(HMODULE hMod, unsigned char *pattern, int patlen)
{
    MODULEINFO mi;
    if (!GetModuleInformation(GetCurrentProcess(), hMod, &mi, sizeof(mi)))
        return 0;

    unsigned char *base = (unsigned char *)mi.lpBaseOfDll;
    DWORD size = mi.SizeOfImage;
    int found = 0;

    for (DWORD off = 0; off + patlen <= size; off++)
    {
        int ok = 1;
        for (int j = 0; j < patlen; j++)
        {
            if (base[off + j] != pattern[j])
            {
                ok = 0;
                break;
            }
        }
        if (ok)
        {
            unsigned int addr = (unsigned int)(base + off);
            printf("    [+] found pattern at 0x%08X\n", addr);
            found++;
        }
    }
    return found;
}

// Try to find JMP ESP (FF E4) in myvuln.dll; prints addresses.
// If out_addrs is non-NULL, it stores up to max_addrs addresses there.
// Returns total matches found.
int find_jmp_esp_fast(unsigned int *out_addrs, int max_addrs)
{
    int total = 0;
    unsigned char jmp_esp_pattern[2] = {0xFF, 0xE4};

    HMODULE hMy = GetModuleHandleA("myvuln.dll");
    if (hMy)
    {
        printf("[SCAN] myvuln.dll JMP ESP (FF E4)...\n\n");
        MODULEINFO mi;
        if (!GetModuleInformation(GetCurrentProcess(), hMy, &mi, sizeof(mi)))
        {
            printf("[ERROR] GetModuleInformation failed for myvuln.dll\n");
            return 0;
        }

        unsigned char *base = (unsigned char *)mi.lpBaseOfDll;
        DWORD size = mi.SizeOfImage;

        for (DWORD off = 0; off + 2 <= size; off++)
        {
            if (base[off] == jmp_esp_pattern[0] && base[off + 1] == jmp_esp_pattern[1])
            {
                unsigned int addr = (unsigned int)(base + off);
                printf("    [+] JMP ESP at 0x%08X\n", addr);
                if (out_addrs && total < max_addrs)
                    out_addrs[total] = addr;
                total++;
            }
        }

        if (total > 0)
        {
            printf("\n[DONE] JMP ESP found in myvuln.dll for this run only.\n");
        }
        else
        {
            printf("\n[NOT_FOUND] No JMP ESP in myvuln.dll\n");
        }
    }
    else
    {
        printf("\n[ERROR] myvuln.dll not loaded!\n");
    }

    return total;
}

// Event analysis summary: what happened + key info for student
void print_event_summary(const char *phase, CONTEXT *ctx, int *eip_offsets, int eip_count)
{
    const char *eip_control = (eip_count > 0) ? "YES" : "NO";

    printf("\n////////////////////////////////////////// EVENTS ANALYSIS /////////////////////////////////////////\n\n");
    printf("[EVENT]         : %s\n", phase);
    printf("[INPUT]         : %d bytes\n", SAFE_INPUT);
    printf("[RECEIVED]      : %d bytes\n", REAL_PAYLOAD_SIZE);
    printf("[EIP CONTROL]   : %s\n", eip_control);
    // AUTO EIP OFFSET HINT
    // OFFSETS block
    if (eip_count > 0)
    {
        printf("[OFFSET]        : ");
        int shown = 0;
        for (int i = 0; i < eip_count && i < 10; i++)
        {
            if (shown > 0)
                printf(", ");
            printf("%d", eip_offsets[i]); // NOTE: use same array or pass it in if needed
            shown++;
        }
        if (eip_count > 10)
            printf(", ...");

        printf("\n\n[!]These are offsets where EIP bytes appear in recv buffer.\n");
        printf("[!]Try the first one as OFFSET_EIP; if pattern is not cyclic,\n");
        printf("[!]verify with a cyclic pattern (findoff.py).\n");
    }
    else
    {
        printf("[OFFSET]        : Not found ! Use cyclic pattern (do NOT use a pure 'AAAA...' pattern).\n");
    }

    printf("\n[REGS]\n\n EIP = 0x%08X  ESP = 0x%08X  EBP = 0x%08X\n",
           (unsigned int)ctx->Eip, (unsigned int)ctx->Esp, (unsigned int)ctx->Ebp);

    if (PRINT_RUNTIME_FINDS)
    {
        printf("\n[RUN-TIME SCAN] Searching myvuln.dll for JMP ESP (FF E4)...\n");
        unsigned int jmp_addrs[16];
        int jmp_count = find_jmp_esp_fast(jmp_addrs, 16);

        if (jmp_count > 0)
        {
            printf("[JMP_ESP] Above addresses are JMP ESP gadgets in myvuln.dll for THIS run.\n");
        }
        else
        {
            printf("[JMP_ESP] No JMP ESP found in myvuln.dll this run.\n");
            printf("[NOT_FOUND_TRY]: Use debugger / different module to find a gadget.\n");
        }
    }
    else
    {
        printf("\n[RUN-TIME SCAN] Skipped (PRINT_RUNTIME_FINDS=0).\n");
    }

    printf("\n/////////////////////////////////////// EVENT ANALYSIS DONE ////////////////////////////////////////\n\n");
}

// Crash handler: prints registers/memory and automatic EIP offset detection
LONG WINAPI crash_handler(EXCEPTION_POINTERS *ExceptionInfo)
{

    fflush(stdout);
    fflush(stderr);
    Sleep(2000);

    printf("\n////////////////////////////////////////// SERVER CRASH DETECTED //////////////////////////////////////////\n");
    CONTEXT *ctx = ExceptionInfo->ContextRecord;

    printf("\n[EXCEPTION CODE] 0x%08X\n", ExceptionInfo->ExceptionRecord->ExceptionCode);
    // Registers
    printf("\n[REGISTERS]\n");
    printf("\n EIP: 0x%08X   ESP: 0x%08X   EBP: 0x%08X\n",
           (unsigned int)ctx->Eip, (unsigned int)ctx->Esp, (unsigned int)ctx->Ebp);
    printf(" EAX: 0x%08X   EBX: 0x%08X   ECX: 0x%08X   EDX: 0x%08X\n",
           (unsigned int)ctx->Eax, (unsigned int)ctx->Ebx,
           (unsigned int)ctx->Ecx, (unsigned int)ctx->Edx);

    // Attempt automatic detection: search recvbuf for EIP value bytes
    unsigned int eip_val = (unsigned int)ctx->Eip;

    // Collect up to 16 candidate offsets where EIP bytes appear in recvbuf
    int eip_offsets[16];
    int eip_count = find_all_u32_offsets(recvbuf, payload_len, eip_val,
                                         eip_offsets, 16);

    // Received buffer
    if (payload_len >= 4)
    {
        printf("\n===================== BUFFER WALK / LAST 128 ======================\n\n");
        int show = (payload_len >= 128) ? 128 : payload_len;
        int start = payload_len - show; /* index of first byte to display */

        for (int row = 0; row < 8; row++)
        {
            int row_start = start + row * 16;

            /* Hex columns: always 16 columns, pad if out-of-range */
            for (int col = 0; col < 16; col++)
            {
                int idx = row_start + col;
                if (idx < start || idx >= (int)payload_len)
                    printf("   "); /* align with "%02X " */
                else
                {
                    if (col == 0)
                        printf(" %02X ", (unsigned char)recvbuf[idx]);
                    else
                        printf("%02X ", (unsigned char)recvbuf[idx]);
                }
            }

            printf("| ");

            /* ASCII columns: print printable ASCII, otherwise '.'; pad with space */
            for (int col = 0; col < 16; col++)
            {
                int idx = row_start + col;
                if (idx < start || idx >= (int)payload_len)
                    putchar(' ');
                else
                {
                    unsigned char c = (unsigned char)recvbuf[idx];
                    if (c >= 32 && c <= 126)
                        putchar(c);
                    else
                        putchar('.');
                }
            }

            printf("\n");
        }
    }

    // Memory walks like a debugger (first 256 bytes)
    printf("\n======================== EIP MEMORY WALK / FIRST 256 =========================\n\n");
    for (int line = 0; line < 16; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Eip + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
            printf("%02X ", 0xCC);
        printf("| ................\n");
    }

    printf("\n========================= ESP MEMORY WALK / FIRST 256 ========================\n\n");
    for (int line = 0; line < 16; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Esp + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            int idx = line * 16 + i;
            if (payload_len > OFF_EIP && OFF_EIP >= 0 && idx < payload_len - OFF_EIP)
                printf("%02X ", (unsigned char)recvbuf[OFF_EIP + idx]);
            else
                printf("?? ");
        }
        printf("| ");
        for (int i = 0; i < 16; i++)
        {
            int idx = line * 16 + i;
            if (payload_len > OFF_EIP && OFF_EIP >= 0 && idx < payload_len - OFF_EIP)
            {
                char c = recvbuf[OFF_EIP + idx];
                printf("%c", (c >= 32 && c <= 126) ? c : '.');
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("\n========================= EBP MEMORY WALK / FIRST 256 ========================\n\n");
    for (int line = 0; line < 16; line++)
    {
        unsigned int addr = (unsigned int)(ctx->Ebp + (line * 16));
        printf("0x%08X: ", addr);
        for (int i = 0; i < 16; i++)
        {
            int idx = OFF_EBP + (line * 16) + i;
            if (idx < payload_len && OFF_EBP >= 0)
                printf("%02X ", (unsigned char)recvbuf[idx]);
            else
                printf("?? ");
        }
        printf("| ");
        for (int i = 0; i < 16; i++)
        {
            int idx = OFF_EBP + (line * 16) + i;
            if (idx < payload_len && OFF_EBP >= 0)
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

    print_event_summary("CRASH", ctx, eip_offsets, eip_count);

    fflush(stdout);
    fflush(stderr);
    Sleep(1000);
    ExitProcess(1);
}

int main()
{
    WSADATA wsa;
    SOCKET s, new_socket;
    struct sockaddr_in server, client;
    int c;

    // Install REAL crash handler
    SetUnhandledExceptionFilter(crash_handler);

    printf("\nVULNSERVER.EXE WITH BUILT-IN DEBUGGER BY SORATHIYA-VIRAL\n");
    printf("Listening on port %d...\n\n", PORT);
    printf("Current config: OFF_EBP=%d  OFF_EIP=%d  PRINT_RUNTIME_FINDS=%d\n\n",
           OFF_EBP, OFF_EIP, PRINT_RUNTIME_FINDS);

    printf("\n///////////////////////////////////////////// STARTING /////////////////////////////////////////////\n\n");

    HMODULE hDll = LoadLibraryA("myvuln.dll");
    if (!hDll)
    {
        printf("[ERROR] Could not load myvuln.dll. Ensure it's in same directory.\n");
        return 1;
    }

    VulnFuncType vuln_func = (VulnFuncType)GetProcAddress(hDll, "EssentialFunc10");
    if (!vuln_func)
    {
        printf("[ERROR] Could not find EssentialFunc10 in myvuln.dll\n");
        return 1;
    }

    WSAStartup(MAKEWORD(2, 2), &wsa);
    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(s, (struct sockaddr *)&server, sizeof(server));
    listen(s, 3);

    static int socket_error_count = 0;

    while (1)
    {
        printf("[+] Waiting for connection...\n");
        c = sizeof(struct sockaddr_in);
        new_socket = accept(s, (struct sockaddr *)&client, &c);

        // Read into buffer and validate return
        payload_len = recv(new_socket, recvbuf, sizeof(recvbuf) - 1, 0);

        if (payload_len == 0)
        {
            printf("[WARN] client closed connection (recv=0)\n");
            closesocket(new_socket);
            continue;
        }

        if (payload_len == SOCKET_ERROR)
        {
            int err = WSAGetLastError();
            socket_error_count++;

            if (socket_error_count <= 5)
            {
                printf("[WARN] Recv SOCKET_ERROR (code=%d) - client abort OR DLL Crashed OR Stack-Currupted !\n", err);
            }
            if (socket_error_count == 6)
            {
                printf("[WARN] Further SOCKET_ERROR events suppressed.\n");
            }

            // FORCE CRASH HANDLER after 10+ errors
            if (socket_error_count >= 10)
            {
                printf("\n[FORCE] 10+ socket errors - Triggering crash handler...\n");
                // Null deref to force unhandled exception -> crash_handler
                volatile int *null_ptr = NULL;
                *null_ptr = 0; // This triggers crash_handler
            }

            closesocket(new_socket);
            Sleep(200);
            continue;
        }

        if (payload_len < 0)
        {
            printf("[WARN] recv returned %d - closing connection.\n", payload_len);
            closesocket(new_socket);
            Sleep(200);
            continue;
        }

        if (payload_len >= (int)sizeof(recvbuf))
            payload_len = sizeof(recvbuf) - 1;
        recvbuf[payload_len] = 0;

        // Echo actual payload length to client
        char lenmsg[64];
        int n = _snprintf(lenmsg, sizeof(lenmsg), "LEN:%d\n", payload_len);
        if (n > 0)
            send(new_socket, lenmsg, n, 0);

        REAL_PAYLOAD_SIZE = payload_len;
        printf("\n[REQUEST] %d bytes received\n", REAL_PAYLOAD_SIZE);

        // Fuzzing detection
        if (payload_len > 160)
        {
            printf("[INFO] FUZZING-LIKE PAYLOAD DETECTED: %d bytes\n", payload_len);
        }

        /* Small debug fingerprint (first/last bytes) */
        if (payload_len > 0)
        {
            int last = payload_len - 1;
            printf("\n[DEBUG_BUFFER]\n");

            /* FIRST_4 line */
            printf(" [FIRST_4] ");
            for (int i = 0; i < 4 && i < payload_len; ++i)
                printf("%02X ", (unsigned char)recvbuf[i]);
            /* pad if fewer than 4 bytes so columns align */
            for (int i = payload_len; i < 4; ++i)
                printf("   ");
            printf("\n");

            /* LAST_4 line */
            printf(" [LAST_4]  ");
            if (payload_len >= 4)
            {
                int start = last - 3;
                for (int i = start; i <= last; ++i)
                    printf("%02X ", (unsigned char)recvbuf[i]);
            }
            else
            {
                /* if fewer than 4 bytes total, show what remains and pad */
                for (int i = 0; i < payload_len; ++i)
                    printf("%02X ", (unsigned char)recvbuf[i]);
                for (int i = payload_len; i < 4; ++i)
                    printf("   ");
            }
            printf("\n");
        }

        printf("\n[EXECUTING] EssentialFunc10() - Crash imminent if vulnerable...\n");
        fflush(stdout);

        // THIS MAY CRASH (caught by handler)
        vuln_func(recvbuf);

        printf("[SAFE RETURN] No Overflow ...\n");
        send(new_socket, "OK\n", 3, 0);
        closesocket(new_socket);

        printf("\n/////////////////////////////////////////////////////////////////\n\n[READY] Next connection...\n");
        Sleep(1000);
    }

    // Cleanup (not normally reached)
    closesocket(s);
    WSACleanup();
    return 0;
}