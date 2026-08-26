#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Entry {
    char key;
    int count;
};

int hashChar(char c, int M) {
    return c % M;
}

int main() {
    setlocale(LC_ALL, "Russian");

    string s;
    cout << "Введите строку: ";
    getline(cin, s);

    int M = 32;
    vector<vector<Entry>> table(M);

    // заполнение таблицы
    for (char c : s) {
        if (c == ' ') continue;
        int h = hashChar(c, M);

        bool found = false;
        for (auto& e : table[h]) {
            if (e.key == c) {
                e.count++;
                found = true;
                break;
            }
        }
        if (!found)
            table[h].push_back({ c, 1 });
    }

    // вывод таблицы
    cout << "\nХеш-таблица букв:\n";
    for (int i = 0; i < M; i++) {
        cout << i << ": ";
        for (auto& e : table[i])
            cout << "(" << e.key << " : " << e.count << ") ";
        cout << "\n";
    }

    // поиск
    char q;
    cout << "\nВведите букву для поиска: ";
    cin >> q;

    int h = hashChar(q, M);
    bool found = false;
    for (auto& e : table[h]) {
        if (e.key == q) {
            cout << "Буква '" << q << "' встречается " << e.count << " раз\n";
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Буква не найдена\n";

    return 0;
}
