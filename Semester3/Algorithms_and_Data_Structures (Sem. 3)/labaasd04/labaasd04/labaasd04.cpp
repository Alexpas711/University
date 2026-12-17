#include <iostream>
#include <climits>
using namespace std;

int D[6][6]{
	{ 0,      28,      21,      59, 12,      27},
	{ 7,       0,      24, INT_MAX, 21,       9},
	{ 9,      32,       0,      13, 11, INT_MAX},
	{ 8, INT_MAX,       5,       0, 16, INT_MAX},
	{14,      13,      15,      10,  0,      22},
	{15,      18, INT_MAX, INT_MAX,  6,       0}
};

int S[6][6]{
	{0, 2, 3, 4, 5, 6},
	{1, 0, 3, 4, 5, 6},
	{1, 2, 0, 4, 5, 6},
	{1, 2, 3, 0, 5, 6},
	{1, 2, 3 ,4, 0, 6},
	{1, 2, 3, 4, 5, 0}
};

int main() {
	setlocale(LC_CTYPE, "Rus");
	for (int k = 0; k < 6; k++) {
		for (int i = 0; i < 6; i++) {
			for (int j = 0; j < 6; j++) {
				if (D[i][k] != INT_MAX && D[k][j] != INT_MAX && D[i][k] + D[k][j] < D[i][j]) {
					D[i][j] = D[i][k] + D[k][j];
					S[i][j] = S[i][k];
				}
			}
		}
	}

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			cout << D[i][j] << "\t";
		}
		cout << "\n";
	}

	cout << "\n";

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			cout << S[i][j] << "\t";
		}
		cout << "\n";
	}
}