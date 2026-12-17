#include <iostream>
#include <stdio.h>
using namespace std;

double modul(double x) {
    if (x < 0)
        return -x;
    return x;
}

int main() {
    setlocale(LC_ALL, "Russian");

    FILE* fA;
    errno_t err;

    err = fopen_s(&fA, "fA.txt", "r");
    if (err != 0) {
        cout << "Не удалось открыть файл fA.txt" << endl;
        return 1;
    }

    double a[100];
    int n = 0;
    float temp;  

    while (fscanf_s(fA, " %f", &temp, sizeof(temp)) == 1) {
        a[n] = temp;   
        n++;
    }

    fclose(fA);

    int x;
    cout << "Введите целое число: ";
    cin >> x;

    double namber = a[0];
    int t = 0;

    double masmin = modul(a[0] - x);

    for (int i = 1; i < n; i++) {
        double mas = modul(a[i] - x);

        if (mas < masmin) {
            masmin = mas;
            namber = a[i];
            t = i;
        }
    }

    cout << "Ближайший элемент: " << namber << endl;
    cout << "Его порядковый номер: " << t + 1 << endl;

    return 0;
}
