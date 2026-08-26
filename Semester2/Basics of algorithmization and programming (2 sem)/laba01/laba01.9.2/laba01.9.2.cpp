#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    FILE* F1;
    FILE* F2;
    errno_t err;

    // строки для записи
    const char* mas[] = {
        "борщ",
        "щи",
        "суп",
        "щавель"
    };

    int n = 4;

    // создаём F1
    err = fopen_s(&F1, "F1.txt", "w");
    if (err != 0) {
        cout << "Не удалось создать F1" << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fputs(mas[i], F1);
        fputc('\n', F1);
    }

    fclose(F1);

    int k;
    cout << "Введите минимальное количество символов: ";
    cin >> k;

    err = fopen_s(&F1, "F1.txt", "r");
    if (err != 0) {
        cout << "Не удалось открыть F1" << endl;
        return 1;
    }

    err = fopen_s(&F2, "F2.txt", "w");
    if (err != 0) {
        cout << "Не удалось создать F2" << endl;
        fclose(F1);
        return 1;
    }

    char a[256];

    while (fgets(a, 256, F1)) {

        int len = strlen(a);

        if (len > 0 && a[len - 1] == '\n') {
            a[len - 1] = '\0';
            len--;
        }

        if (len > k) {
            fputs(a, F2);
            fputc('\n', F2);
        }
    }

    fclose(F1);
    fclose(F2);

    cout << "Готово. Подходящие строки записаны в F2.txt" << endl;

    return 0;
}
