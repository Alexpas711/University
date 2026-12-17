#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

struct City {
    string name;
    int population;
};

struct HashTable {
    int M; // размер таблицы
    vector<vector<City>> table;

    HashTable(int size) : M(size), table(size) {}

    // XOR-хеширование для численности населения
    unsigned long long xorHash(int key) {
        unsigned long long h = key;
        h ^= (h << 13);
        h ^= (h >> 7);
        h ^= (h << 17);
        return h % M;
    }

    // вставка города
    void insert(const string& name, int population) {
        unsigned long long h = xorHash(population);
        table[h].push_back({ name, population });
    }

    // поиск города по населению
    bool find(int population) {
        unsigned long long h = xorHash(population);
        for (auto& c : table[h]) {
            if (c.population == population)
                return true;
        }
        return false;
    }

    // удаление
    void removeKey(int population) {
        unsigned long long h = xorHash(population);
        auto& chain = table[h];

        for (size_t i = 0; i < chain.size(); i++) {
            if (chain[i].population == population) {
                chain.erase(chain.begin() + i);
                return;
            }
        }
    }

    // вывод таблицы
    void printTable() {
        cout << "\nХеш-таблица (размер " << M << "):\n";
        for (int i = 0; i < M; i++) {
            cout << i << ": ";
            if (table[i].empty()) {
                cout << "[EMPTY]";
            }
            else {
                for (auto& c : table[i]) {
                    cout << "(" << c.name << ", " << c.population << ") ";
                }
            }
            cout << "\n";
        }
    }
};

// измерение времени поиска
double measureFind(HashTable& ht, int key, int repeats) {
    clock_t start = clock();
    for (int i = 0; i < repeats; i++)
        ht.find(key);
    clock_t end = clock();
    return (double)(end - start) / repeats;
}

int main() {
    setlocale(LC_ALL, "Russian");

    HashTable ht(16); // размер таблицы

    // тестовые данные
    ht.insert("Минск", 2000000);
    ht.insert("Гродно", 370000);
    ht.insert("Брест", 350000);
    ht.insert("Гомель", 500000);
    ht.insert("Витебск", 360000);

    ht.printTable();

    cout << "\nСреднее время поиска (ticks): "
        << measureFind(ht, 360000, 10000) << endl;

    return 0;
}
