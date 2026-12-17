#include <iostream>
#include <string>
using namespace std;
int main() {
	setlocale(LC_CTYPE, "Rus");
	int N;
	cout << "Введите вместимость рюкзака: ";
	cin >> N;
	if (N < 0) {
		cout << "Ошибка ввода";
		return 1;
	}
	int count;
	cout << "Введите количество товаров ";
	cin >> count;
	if (count <= 0) {
		cout << "Ошибка ввода";
		return 1;
	}
	string* Nproduct = new string[count];
	int* Pproduct = new int[count];
	int* Wproduct = new int[count];
	for (int i = 0; i < count; i++) {
		cout << "Именование товара номер " << i + 1 << " :";
		cin >> Nproduct[i];
		cout << "Вес товара номер " << i + 1 << " :";
		cin >> Wproduct[i];
		if (Wproduct[i] <= 0) {
			cout << "Ошибка ввода";
			return 1;
		}
		cout << "Цена товара номер " << i + 1 << " :";
		cin >> Pproduct[i];
		if (Pproduct[i] <= 0) {
			cout << "Ошибка ввода";
			return 1;
		}
	}
	int** Darr = new int* [count + 1];
	for (int i = 0; i <= count; i++) {
		Darr[i] = new int[N + 1];   
	}
	for (int i = 0; i <= count; i++) {
		for (int j = 0; j <= N; j++) {
			if (i == 0 || j == 0) {
				Darr[i][j] = 0;
			}
			else if (Wproduct[i - 1] <= j) {
				int no = Darr[i - 1][j];
				int yes = Pproduct[i - 1] + Darr[i - 1][j - Wproduct[i - 1]];
				if (yes > no) {
					Darr[i][j] = yes;
				}
				else {
					Darr[i][j] = no;
				}
			}
			else {
				Darr[i][j] = Darr[i - 1][j];
			}
		}
	}
	cout << endl << "Матрица:" << endl;
	for (int i = 0; i <= count; i++) {
		for (int j = 0; j <= N; j++) {
			cout << Darr[i][j] << "\t";
		}
		cout << endl;
	}
	cout << endl;
	cout << "Максимальная стоимость: " << Darr[count][N] << endl;
	int j = N;
	for (int i = count; i > 0; i--) {
		if (Darr[i][j] != Darr[i - 1][j]) {
			cout << "Товар: " << Nproduct[i - 1] << " Стоимость: " << Pproduct[i - 1] << " Вес: " << Wproduct[i - 1] << endl;
			j -= Wproduct[i - 1];
		}
	}
	for (int i = 0; i <= count; i++) {
		delete[] Darr[i];
	}
	delete[] Darr;
	delete[] Nproduct;
	delete[] Pproduct;
	delete[] Wproduct;
}