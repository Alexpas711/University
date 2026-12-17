#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

// Ручное сравнение слов
bool equalWords(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return true;
}

// Копирование слова вручную
void copyWord(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Проверка: есть ли в строке слова, совпадающие со вторым словом
bool hasSecondWordDuplicate(const char* line) {
    char words[100][100];
    int count = 0;

    char word[100];
    int wi = 0;

    // Разбиваем строку на слова
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ') {
            word[wi++] = line[i];
        }
        else if (wi > 0) {
            word[wi] = '\0';
            copyWord(words[count++], word);
            wi = 0;
        }
    }
    if (wi > 0) {
        word[wi] = '\0';
        copyWord(words[count++], word);
    }

    if (count < 2) return false;

    // Второе слово
    char second[100];
    copyWord(second, words[1]);

    // Ищем совпадения
    for (int i = 2; i < count; i++) {
        if (equalWords(words[i], second))
            return true;
    }

    return false;
}

// Подсчёт цифр в строке
int countDigitsInLine(const char* line) {
    int c = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] >= '0' && line[i] <= '9')
            c++;
    }
    return c;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    ifstream fin("FILE1.txt");
    ofstream fout("FILE2.txt");

    char line[256];
    char lastLine[256] = "";

    // Копируем строки по условию
    while (fin.getline(line, 255)) {
        if (hasSecondWordDuplicate(line)) {
            fout << line << endl;
            // Запоминаем последнюю записанную строку
            int i = 0;
            while ((lastLine[i] = line[i]) != '\0') i++;
        }
    }

    fin.close();
    fout.close();

    // Подсчёт цифр в последней строке FILE2
    int digits = countDigitsInLine(lastLine);

    cout << "Последняя строка FILE2: " << lastLine << endl;
    cout << "Количество цифр в последней строке: " << digits << endl;

    return 0;
}