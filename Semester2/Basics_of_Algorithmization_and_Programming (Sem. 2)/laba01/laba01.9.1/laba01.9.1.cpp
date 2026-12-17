#include <iostream>
#include <stdio.h>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    FILE* fileA;
    FILE* fileB;
    errno_t err;

    err = fopen_s(&fileA, "fileA.txt", "r");
    if (err != 0) {
        cout << "Не удалось открыть fileA" << endl;
        return 1;
    }

    int a[200];
    int n = 0;

    while (fscanf_s(fileA, "%d", &a[n]) == 1) {
        n++;
    }

    fclose(fileA);

    err = fopen_s(&fileB, "fileB.txt", "w");
    if (err != 0) {
        cout << "Не удалось создать fileB" << endl;
        return 1;
    }

    int b[200];
    int m = 0;

    for (int i = 0; i < n; i++) {
        bool found = false;

        for (int j = 0; j < m; j++) {
            if (a[i] == b[j]) {
                found = true;
                break;
            }
        }

        if (!found) {
            b[m] = a[i];
            m++;
        }
    }

    for (int i = 0; i < m; i++) {
        fprintf(fileB, "%d ", b[i]);
    }

    fclose(fileB);

    cout << "Готово. Уникальные числа записаны в fileB.txt" << endl;

    return 0;
}
