// vulnserver.c - simple TCP server calling vulnerable DLL functions

#include <winsock2.h>
#include <windows.h>
#include <stdio.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 9999

typedef void (*VulnFuncType)(char *);

int main() {
    WSADATA wsa;
    SOCKET s, new_socket;
    struct sockaddr_in server, client;
    int c, recv_size;
    char recvbuf[2048];

    printf("Starting server...\n");

    // Load DLL dynamically
    HMODULE hDll = LoadLibrary("myvuln.dll");
    if (!hDll) {
        printf("Failed to load myvuln.dll\n");
        return 1;
    }
    VulnFuncType vuln_func = (VulnFuncType)GetProcAddress(hDll, "EssentialFunc10");
    if (!vuln_func) {
        printf("Failed to find EssentialFunc10 in DLL\n");
        return 1;
    }

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed to initialize Winsock\n");
        return 1;
    }

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        printf("Could not create socket\n");
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if(bind(s, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(s);
        WSACleanup();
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
        return 1;
    }

    printf("Connection accepted\n");

    recv_size = recv(new_socket, recvbuf, sizeof(recvbuf) - 1, 0);
    if (recv_size > 0) {
        recvbuf[recv_size] = '\0';
        vuln_func(recvbuf); // Call vulnerable function inside DLL
        send(new_socket, "OK\n", 3, 0);
    }

    closesocket(new_socket);
    closesocket(s);
    WSACleanup();

    FreeLibrary(hDll);

    return 0;
}
