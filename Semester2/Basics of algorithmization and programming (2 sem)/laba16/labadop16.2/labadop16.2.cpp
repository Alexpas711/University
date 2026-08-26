#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

int hashStr(const string& s, int M) {
    unsigned long long h = 0;
    for (char c : s)
        h = (h * 131 + c) % M;
    return h;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int M;
    cout << "Введите размер хеш-таблицы: ";
    cin >> M;

    vector<vector<string>> table(M);

    ifstream fin("input.txt");
    string word;

    while (fin >> word) {
        int h = hashStr(word, M);
        table[h].push_back(word);
    }

    // вывод таблицы
    cout << "\nХеш-таблица слов:\n";
    for (int i = 0; i < M; i++) {
        cout << i << ": ";
        for (auto& w : table[i])
            cout << w << " ";
        cout << "\n";
    }

    // поиск слова
    cout << "\nВведите слово для поиска: ";
    cin >> word;

    int h = hashStr(word, M);
    bool found = false;
    for (auto& w : table[h]) {
        if (w == word) {
            cout << "Слово найдено\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "Слово не найдено\n";

    // удаление слов по первой букве
    char c;
    cout << "\nУдалить слова, начинающиеся на букву: ";
    cin >> c;

    for (int i = 0; i < M; i++) {
        auto& chain = table[i];
        for (size_t j = 0; j < chain.size(); ) {
            if (chain[j][0] == c)
                chain.erase(chain.begin() + j);
            else
                j++;
        }
    }

    // вывод после удаления
    cout << "\nТаблица после удаления:\n";
    for (int i = 0; i < M; i++) {
        cout << i << ": ";
        for (auto& w : table[i])
            cout << w << " ";
        cout << "\n";
    }

    return 0;
}
