#include <iostream>
#include <cstdlib>
using namespace std;

#define DEBUG
#define Eight(fk) ((fk) % 8 == 0)
int main() {
	setlocale(LC_CTYPE, "Russian");
	int n, fk;
	cout << "Введите n: ";
	cin >> n;
	int* X = new int[n];
	cout << "Заполните массив целыми положительными числами: " << endl;
	for (int i = 0; i < n; i++) {
		cin >> X[i];
	}

#ifdef DEBUG
	cout << "[DEBUG] Массив успешно заполнен.\n"; 
#endif

	for (int i = 0; i < n; i++) {
		fk = 1;
		for (int j = 1; j <= X[i]; j++) {
			fk *= j;
		}
		if (Eight(fk)) {
			cout << "Первый факториал, который делится на 8: !" << X[i] << " = " << fk << endl;
			break;
		}
	}
	delete[] X;
}