#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct HelpEntry {
    string word;
    string help;
};

int hashStr(const string& s, int M) {
    unsigned long long h = 0;
    for (char c : s)
        h = (h * 131 + c) % M;
    return h;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int M = 23;
    vector<vector<HelpEntry>> table(M);

    // список ключевых слов
    vector<HelpEntry> reserved = {
        {"int", "Целочисленный тип"},
        {"float", "Тип с плавающей точкой"},
        {"double", "Двойная точность"},
        {"char", "Символьный тип"},
        {"void", "Отсутствие значения"},
        {"return", "Возврат значения"},
        {"if", "Условный оператор"},
        {"else", "Альтернативная ветка"},
        {"for", "Цикл с параметром"},
        {"while", "Цикл с условием"},
        {"break", "Прерывание цикла"},
        {"continue", "Переход к следующей итерации"},
        {"switch", "Множественный выбор"},
        {"case", "Ветка switch"},
        {"default", "Ветка по умолчанию"},
        {"class", "Определение класса"},
        {"struct", "Структура"},
        {"public", "Открытая область"},
        {"private", "Закрытая область"},
        {"protected", "Защищённая область"}
    };

    // вставка
    for (auto& e : reserved) {
        int h = hashStr(e.word, M);
        table[h].push_back(e);
    }

    // поиск
    string q;
    cout << "Введите слово: ";
    cin >> q;

    int h = hashStr(q, M);
    bool found = false;
    for (auto& e : table[h]) {
        if (e.word == q) {
            cout << "HELP: " << e.help << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Слово не найдено. Добавить? (1/0): ";
        int x;
        cin >> x;
        if (x == 1) {
            cout << "Введите подсказку: ";
            cin.ignore();
            string help;
            getline(cin, help);
            table[h].push_back({ q, help });
            cout << "Добавлено.\n";
        }
    }

    return 0;
}
