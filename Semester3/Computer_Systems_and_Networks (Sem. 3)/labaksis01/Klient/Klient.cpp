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

    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        cerr << "Ошибка создания сокета: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    struct sockaddr_in peer;
    peer.sin_family = AF_INET;
    peer.sin_port = htons(1280);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (struct sockaddr*)&peer, sizeof(peer)) == SOCKET_ERROR) {
        cerr << "Ошибка подключения к серверу: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int a, b;
    cout << "Введите два числа через пробел: ";
    if (!(cin >> a >> b)) {
        cout << "Некорректный ввод!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char buf[100];
    sprintf(buf, "%d %d", a, b);

    auto start_time = chrono::high_resolution_clock::now();

    send(s, buf, (int)strlen(buf), 0);

    char buf2[255];
    int n = recv(s, buf2, sizeof(buf2) - 1, 0);

    auto end_time = chrono::high_resolution_clock::now();

    if (n > 0) {
        buf2[n] = '\0';

        chrono::duration<double> duration = end_time - start_time;

        cout << "НОД (GCD) = " << buf2 << endl;
        cout << "Время ожидания ответа: " << duration.count() << " сек." << endl;
    }
    else {
        cout << "Сервер разорвал соединение или произошла ошибка." << endl;
    }

    closesocket(s);
    WSACleanup();

    cout << "\nНажмите Enter для выхода из программы...";
    cin.ignore(10000, '\n');
    cin.get(); 

    return 0;
}