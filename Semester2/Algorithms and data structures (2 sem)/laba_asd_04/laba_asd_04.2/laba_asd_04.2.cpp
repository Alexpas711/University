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
}

int main() {
    srand(time(0));
    setlocale(LC_CTYPE, "Russian");

    short N;
    cout << "Введите количество участников: ";
    cin >> N;
    if (N < 1 || N > 10000) {
        cout << "Количество чисел должно быть положительным и не превышать 10000." << endl;
        return 0;
    }

    short* massiv = new short[N];
    cout << "\nРезультаты участников: ";
    for (short i = 0; i < N; i++) {
        massiv[i] = rand() % 100 + 1;
        cout << massiv[i] << " ";
    }
    cout << endl;

    sort(massiv, N);
    cout << "Результат сортировки: ";
    for (int i = 0; i < N; i++) {
        cout << massiv[i] << " ";
    }
    int сount = 0;
    int topmassiv[3];
    for (int i = 0; i < N && сount < 3; i++) {
        if (i == 0 || massiv[i] != massiv[i - 1]) {
            topmassiv[сount] = massiv[i];
            сount++;
        }
    }

    int prizery = 0;
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < сount; k++) {
            if (massiv[i] == topmassiv[k]) {
                prizery++;
                break;
            }
        }
    }

    cout << "Число призеров: " << prizery << endl;

    delete[] massiv;
    return 0;
}