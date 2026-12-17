#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

// Ручная проверка: является ли слово числом
bool isNumber(const char* w) {
    int i = 0;
    if (w[0] == '\0') return false;

    while (w[i] != '\0') {
        if (w[i] < '0' || w[i] > '9')
            return false;
        i++;
    }
    return true;
}
// Ручная проверка: число чётное?
bool isEven(const char* w) {
    int i = 0;
    while (w[i] != '\0') i++;
    char last = w[i - 1];
    return (last == '0' || last == '2' || last == '4' || last == '6' || last == '8');
}
// Функция записи строки в файл
void writeToFile(const char* filename, const char* text) {
    ofstream f(filename);
    f << text;
    f.close();
}
// Функция чтения строки из файла
void readFromFile(const char* filename, char* buffer) {
    ifstream f(filename);
    f.getline(buffer, 255);
    f.close();
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    char input[256];
    char line[256];

    cout << "Введите строку (слова и числа через пробел):\n";
    cin.getline(input, 255);

    // Запись строки в файл
    writeToFile("STR.txt", input);

    // Чтение строки из файла
    readFromFile("STR.txt", line);

    cout << "\nЧётные числа строки:\n";

    // Разбор строки вручную
    char word[100];
    int wi = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ') {
            word[wi++] = line[i];
        }
        else if (wi > 0) {
            word[wi] = '\0';

            if (isNumber(word) && isEven(word))
                cout << word << " ";

            wi = 0;
        }
    }

    // Последнее слово
    if (wi > 0) {
        word[wi] = '\0';
        if (isNumber(word) && isEven(word))
            cout << word;
    }

    cout << endl;
    return 0;
}