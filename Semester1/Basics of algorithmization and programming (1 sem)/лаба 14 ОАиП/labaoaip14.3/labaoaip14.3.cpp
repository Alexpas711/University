#include <iostream>
using namespace std;

void main() {
    setlocale(LC_CTYPE, "Russian");
    const int n = 2, m = 4;
    int B[n][m];
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> *(*(B + i) + j);
    cout << "\nИсходный массив:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cout << *(*(B + i) + j) << "\t";
        cout << endl;
    }
    cout << "\nМинимальные элементы каждой строки:" << endl;
    for (int i = 0; i < n; i++) {
        int min = *(*(B + i));
        for (int j = 1; j < m; j++) {
            if (min > *(*(B + i) + j)) {
                min = *(*(B + i) + j);
            }
        }
        cout << "Строка " << i << ": минимальный элемент = " << min << endl;
    }
}