#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

struct HashTable {
    struct Entry {
        string key;
        bool used = false;
        bool deleted = false;
    };

    vector<Entry> table;
    int M;
    int count;

    HashTable(int size) : M(size), count(0), table(size) {}

    //Простая хеш-функция
    unsigned long long hashStr(const string& s) {
        unsigned long long h = 5381;
        for (char c : s)
            h = ((h << 5) + h) + c;
        return h;
    }

    double loadFactor() const {
        return (double)count / M;
    }

    //Увеличение размера таблицы ×2
    void rehash() {
        int newM = M * 2;
        vector<Entry> old = table;

        table = vector<Entry>(newM);
        M = newM;
        count = 0;

        for (auto& e : old)
            if (e.used && !e.deleted)
                insert(e.key);
    }

    //Вставка строки
    void insert(const string& key) {
        if (loadFactor() >= 0.8)
            rehash();

        unsigned long long h = hashStr(key) % M;

        for (int i = 0; i < M; i++) {
            int idx = (h + i) % M;

            if (!table[idx].used || table[idx].deleted) {
                table[idx].key = key;
                table[idx].used = true;
                table[idx].deleted = false;
                count++;
                return;
            }
        }
    }

    //Поиск строки
    bool find(const string& key) {
        unsigned long long h = hashStr(key) % M;

        for (int i = 0; i < M; i++) {
            int idx = (h + i) % M;

            if (!table[idx].used && !table[idx].deleted)
                return false;

            if (table[idx].used && !table[idx].deleted && table[idx].key == key)
                return true;
        }
        return false;
    }

    //Удаление строки
    void removeKey(const string& key) {
        unsigned long long h = hashStr(key) % M;

        for (int i = 0; i < M; i++) {
            int idx = (h + i) % M;

            if (!table[idx].used && !table[idx].deleted)
                return;

            if (table[idx].used && table[idx].key == key) {
                table[idx].deleted = true;
                return;
            }
        }
    }

    //Вывод таблицы по индексам
    void printTable() {
        cout << "\nХеш-таблица размером " << M << "\n";
        for (int i = 0; i < M; i++) {
            cout << i << ": ";
            if (!table[i].used && !table[i].deleted)
                cout << "[EMPTY]";
            else if (table[i].deleted)
                cout << "[DELETED]";
            else
                cout << table[i].key;
            cout << "\n";
        }
    }
};

// время поиска
double measureFind(HashTable& ht, const string& key) {
    clock_t start = clock();
    ht.find(key);
    clock_t end = clock();
    return (double)(end - start);
}
int main() {
    HashTable ht(16);
    setlocale(LC_CTYPE, "Rus");
    // Заполняем таблицу
    for (int i = 0; i < 40; i++) {
        ht.insert("str" + to_string(i));
    }
    // Вывод таблицы
    ht.printTable();
    // Измеряем время поиска
    double total = 0;
    for (int i = 0; i < 10000; i++)
        total += measureFind(ht, "str20");

    cout << "Среднее время поиска (clock ticks): "
        << total / 10000 << endl;

    return 0;
}
