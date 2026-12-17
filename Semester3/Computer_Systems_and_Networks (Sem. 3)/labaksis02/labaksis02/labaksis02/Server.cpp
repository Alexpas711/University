#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <cstring>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main(void) {
	WORD wVersionRequested; WSADATA wsaData;
	int err; wVersionRequested = MAKEWORD(2, 2);
	err = WSAStartup(wVersionRequested, &wsaData);

	SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (s == INVALID_SOCKET) {
		cout << "socket: " << WSAGetLastError() << endl;
		WSACleanup(); return 1;
	}

	struct sockaddr_in ad; ad.sin_port = htons(1024); ad.sin_family = AF_INET;
	ad.sin_addr.s_addr = htonl(INADDR_ANY);

	BOOL reuse = TRUE;
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
		(const char*)&reuse, sizeof(reuse));

	if (bind(s, (struct sockaddr*)&ad, sizeof(ad))
		== SOCKET_ERROR) {
		cout << "bind: " << WSAGetLastError() << endl;
		closesocket(s); WSACleanup(); return 1;
	}

	char b[10100];
	char result[10100];   
	sockaddr_in from;
	int fromlen = sizeof(from);

	while (true) {
		int rv = recvfrom(s, b, sizeof(b) - 1, 0,
			(struct sockaddr*)&from, &fromlen);
		if (rv == SOCKET_ERROR) {
			cout << "recvfrom failed: "
				<< WSAGetLastError() << endl;
			continue;
		}
		b[rv] = '\0';
		cout << "Prinyato: " << b << endl;

		int len = (int)strlen(b);
		int removed = 0;

		if (len == 10) {
			char tmp[200];
			int j = 0;
			for (int i = 0; i < len; i++) {
				if (b[i] >= 'A' && b[i] <= 'Z') {
					removed++;     
				}
				else {
					tmp[j++] = b[i];
				}
			}
			tmp[j] = '\0';
			strcpy(result, tmp);
		}
		else {
			strcpy(result, b);
		}
		char response[220];
		sprintf(response, "%d %s", removed, result);
		sendto(s, response, (int)strlen(response), 0,
			(struct sockaddr*)&from, fromlen);
	}
	closesocket(s);
	WSACleanup();
	return 0;
}