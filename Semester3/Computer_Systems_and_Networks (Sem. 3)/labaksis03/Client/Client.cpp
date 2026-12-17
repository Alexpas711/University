#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <chrono>

using namespace std;
#pragma comment(lib, "ws2_32.lib")

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        cerr << "socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    struct sockaddr_in peer;
    peer.sin_family = AF_INET;
    peer.sin_port = htons(1280);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (struct sockaddr*)&peer, sizeof(peer)) == SOCKET_ERROR) {
        cerr << "connect: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char detail_name[100];
    cout << "Введите наименование детали: ";
    cin >> detail_name;

    auto start_time = chrono::high_resolution_clock::now();

    send(s, detail_name, (int)strlen(detail_name), 0);

    char buf2[255];
    int n = recv(s, buf2, sizeof(buf2) - 1, 0);

    auto end_time = chrono::high_resolution_clock::now();

    if (n > 0) {
        buf2[n] = '\0';
        chrono::duration<double> duration = end_time - start_time;

        cout << "Общее количество изделий: " << buf2 << endl;
        cout << "Время ожидания ответа: " << duration.count() << " сек." << endl;
    }
    else {
        cout << "Ошибка получения данных." << endl;
    }

    closesocket(s);
    WSACleanup();

    cout << "\nНажмите Enter для выхода из программы...";
    cin.ignore(10000, '\n');
    cin.get();

    return 0;
}