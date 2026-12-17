#include <iostream>
#include <ctime>
using namespace std;

void sort(short* massiv, short N) {
    for (short i = 0; i < N - 1; i++) {
        for (short j = 0; j < N - 1 - i; j++) {
            if (massiv[j] < massiv[j + 1]) {
                short temp = massiv[j];
                massiv[j] = massiv[j + 1];
                massiv[j + 1] = temp;
            }
        }
    }

    short* chek = new short[N];
    short left = 0;       
    short right = N - 1;  

    for (short i = 0; i < N; i++) {
        if (i % 2 == 0)
            chek[i] = massiv[left++];  
        else
            chek[i] = massiv[right--]; 
    }

    cout << "Порядок пробивания: ";
    long sum = 0;
    for (short i = 0; i < N; i++) {
        cout << chek[i];
        if (i % 2 == 0) sum += chek[i]; 
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << "Максимальная сумма чека: " << sum << endl;

    delete[] chek;
}
int main() {
	srand(time(0));
	setlocale(LC_CTYPE, "Russian");
	short N;
	cout << "Введите количество товаров: ";
	cin >> N;

	if (N < 1 || N > 10000) {
		cout << "Количество чисел должно быть положительным и не превышать 10000." << endl;
		return 0;
	}
	short* massiv = new short[N];
	cout << "\nСтоимость товаров ";
	for (short i = 0; i < N; i++) {
		massiv[i] = rand() % 100 + 1;
		cout << massiv[i] << " ";
	}
	cout << endl;
	sort(massiv, N);
}