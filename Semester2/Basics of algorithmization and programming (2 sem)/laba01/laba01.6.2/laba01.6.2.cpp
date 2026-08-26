#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    FILE* F1;
    FILE* F2;
    errno_t err;

    // Массив строк для записи в F1
    const char* a[] = {
        "мама",
        "трава",
        "окно",
        "линия",
        "вода",
        "гора"
    };

    int n = 6;

    // Создаём и заполняем F1
    err = fopen_s(&F1, "F1.txt", "w");
    if (err != 0) {
        cout << "Не удалось создать файл F1" << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fputs(a[i], F1);
        fputc('\n', F1);
    }

    fclose(F1);

    // Открываем F1 для чтения
    err = fopen_s(&F1, "F1.txt", "r");
    if (err != 0) {
        cout << "Не удалось открыть файл F1" << endl;
        return 1;
    }

    // Открываем F2 для записи
    err = fopen_s(&F2, "F2.txt", "w");
    if (err != 0) {
        cout << "Не удалось создать файл F2" << endl;
        fclose(F1);
        return 1;
    }

    char mas[256];
    int index = 1; // номер строки (начинаем с 1)

    // Читаем строки из F1
    while (fgets(mas, 256, F1)) {

        // Если строка чётная — копируем
        if (index % 2 == 0) {
            fputs(mas, F2);
        }

        index++;
    }

    fclose(F1);
    fclose(F2);

    cout << "Готово. Чётные строки записаны в F2.txt" << endl;

    return 0;
}
