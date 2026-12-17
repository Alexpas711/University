#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment (lib, "ws2_32.lib")
using namespace std;

struct Detail {
    char name[50];
    int count;
    int workshop;
};

Detail database[7] = {
    {"Болт", 150, 1},
    {"Гайка", 300, 1},
    {"Шпилька", 75, 2},
    {"Болт", 200, 3},
    {"Втулка", 120, 2},
    {"Шайба", 500, 1},
    {"Гайка", 150, 3}
};

DWORD WINAPI ThreadFunc(LPVOID param) {
    SOCKET s2 = *(SOCKET*)param;
    delete (SOCKET*)param;

    char b[255];
    int n;

    while ((n = recv(s2, b, sizeof(b) - 1, 0)) > 0) {
        b[n] = '\0';

        while (n > 0 && (b[n - 1] == '\r' || b[n - 1] == '\n' || b[n - 1] == ' ')) {
            b[--n] = '\0';
        }

        int total = 0;
        for (int i = 0; i < 7; i++) {
            if (_stricmp(database[i].name, b) == 0) {
                total += database[i].count;
            }
        }

        char res[100];
        _itoa(total, res, 10);

  

        send(s2, res, (int)strlen(res), 0);
    }

    closesocket(s2);
    return 0;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) {
        cerr << "socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    BOOL reuse = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));

    struct sockaddr_in local;
    local.sin_family = AF_INET;
    local.sin_port = htons(1280);
    local.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (struct sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cerr << "bind: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "listen: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Server started, waiting for clients..." << endl;

    while (true) {
        sockaddr_in remote_addr;
        int size = sizeof(remote_addr);
        SOCKET client_socket = accept(s, (struct sockaddr*)&remote_addr, &size);

        if (client_socket == INVALID_SOCKET) {
            cerr << "accept: " << WSAGetLastError() << endl;
            break;
        }

        SOCKET* arg = new SOCKET(client_socket);
        HANDLE h = CreateThread(NULL, 0, ThreadFunc, arg, 0, NULL);

        if (h) {
            CloseHandle(h);
        }
        else {
            closesocket(client_socket);
            delete arg;
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}