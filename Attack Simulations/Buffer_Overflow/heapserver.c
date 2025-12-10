// heap_vulnserver.c - simple TCP server demonstrating heap-based exploitation

#include <winsock2.h>
#include <windows.h>
#include <stdio.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 9999
#define HEAP_BUFFER_SIZE 512  // intentionally small for overflow demo

typedef void (*VulnFuncType)(char *);

int main() {
    WSADATA wsa;
    SOCKET s, new_socket;
    struct sockaddr_in server, client;
    int c, recv_size;
    char *heapbuf = NULL;

    printf("Starting heap-based vuln server...\n");

    // Load DLL dynamically
    HMODULE hDll = LoadLibrary("myvuln.dll");
    if (!hDll) {
        printf("Failed to load myvuln.dll\n");
        return 1;
    }
    VulnFuncType vuln_func = (VulnFuncType)GetProcAddress(hDll, "EssentialFunc10");
    if (!vuln_func) {
        printf("Failed to find EssentialFunc10 in DLL\n");
        FreeLibrary(hDll);
        return 1;
    }

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed to initialize Winsock\n");
        FreeLibrary(hDll);
        return 1;
    }

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        printf("Could not create socket\n");
        WSACleanup();
        FreeLibrary(hDll);
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if(bind(s, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(s);
        WSACleanup();
        FreeLibrary(hDll);
        return 1;
    }

    listen(s, 3);
    printf("Listening on port %d...\n", PORT);

    c = sizeof(struct sockaddr_in);
    new_socket = accept(s, (struct sockaddr *)&client, &c);
    if (new_socket == INVALID_SOCKET) {
        printf("Accept failed\n");
        closesocket(s);
        WSACleanup();
        FreeLibrary(hDll);
        return 1;
    }

    printf("Connection accepted\n");

    // Allocate a buffer on the heap
    heapbuf = (char *)HeapAlloc(GetProcessHeap(), 0, HEAP_BUFFER_SIZE);
    if (!heapbuf) {
        printf("Heap allocation failed\n");
        closesocket(new_socket);
        closesocket(s);
        WSACleanup();
        FreeLibrary(hDll);
        return 1;
    }

    // Receive data into a temporary buffer for demonstration
    char recvbuf[2048];
    recv_size = recv(new_socket, recvbuf, sizeof(recvbuf) - 1, 0);
    if (recv_size > 0) {
        recvbuf[recv_size] = '\0';

        // Intentionally unsafe copy WITHOUT bounds checking causes heap buffer overflow
        // Demonstrates classic heap overflow behavior susceptible to exploitation
        strcpy(heapbuf, recvbuf); // vulnerable copy into smaller heap buffer

        // Call vulnerable function passing heap buffer pointer
        vuln_func(heapbuf);

        send(new_socket, "OK\n", 3, 0);
    }

    HeapFree(GetProcessHeap(), 0, heapbuf);
    closesocket(new_socket);
    closesocket(s);
    WSACleanup();

    FreeLibrary(hDll);

    return 0;
}
