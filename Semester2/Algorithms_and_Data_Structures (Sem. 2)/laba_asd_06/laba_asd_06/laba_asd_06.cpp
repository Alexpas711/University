#include <iostream>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;
#define INT_MAX 32767
struct Node {
    int    phone; 
    string fio;   
    Node* next;
};
//xеш-таблица
struct HashTable {
    Node** buckets; 
    int    size;    
    int    count;   
};
//xеш-функция
int hashIndex(int key, int size) {
    return key % size;
}
//пустая хеш-таблица
HashTable* createTable(int size) {
    HashTable* t = new HashTable;
    t->size = size;
    t->count = 0;
    t->buckets = new Node * [size];
    for (int i = 0; i < size; i++)
        t->buckets[i] = nullptr;
    return t;
}
//добавить
void insert(HashTable* t, int phone, const string& fio) {
    int   idx = hashIndex(phone, t->size);
    Node* node = new Node{ phone, fio, t->buckets[idx] };
    t->buckets[idx] = node;
    t->count++;
}
//найти
Node* search(HashTable* t, int phone) {
    int   idx = hashIndex(phone, t->size);
    Node* cur = t->buckets[idx];
    while (cur) {
        if (cur->phone == phone) return cur;
        cur = cur->next;
    }
    return nullptr;
}
//удалить
bool remove(HashTable* t, int phone) {
    int   idx = hashIndex(phone, t->size);
    Node* cur = t->buckets[idx];
    Node* prev = nullptr;
    while (cur) {
        if (cur->phone == phone) {
            if (prev) prev->next = cur->next;
            else      t->buckets[idx] = cur->next;
            delete cur;
            t->count--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}
//вывод
void print(HashTable* t) {
    cout << "\nТаблица (размер=" << t->size
        << ", записей=" << t->count << ")\n";
    for (int i = 0; i < t->size; i++) {
        cout << "[" << i << "]: ";
        Node* cur = t->buckets[i];
        if (!cur) { 
            cout << "пусто\n"; continue; 
        }
        while (cur) {
            cout << cur->phone << " / " << cur->fio;
            if (cur->next) cout << " -> ";
            cur = cur->next;
        }
        cout << "\n";
    }
    cout << string(40, '-') << "\n";
}
//уничтожить таблицу
void destroy(HashTable* t) {
    for (int i = 0; i < t->size; i++) {
        Node* cur = t->buckets[i];
        while (cur) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
    }
    delete[] t->buckets;
    delete t;
}
//время
void research() {
    int sizes[] = { 16, 32, 64, 128 };
    int nSizes = 4;
    cout << "\nИсследование времени\n";
    for (int s = 0; s < nSizes; s++) {
        int sz = sizes[s];
        HashTable* t = createTable(sz);
        //случайные элементы
        int elements = sz * 10;
        for (int i = 0; i < elements; i++) {
            int phone = 1 + rand() % INT_MAX;
            insert(t, phone, "Alex_" + to_string(i));
        }
        //10000 поисков
        int N = 10000;
        auto t0 = high_resolution_clock::now();
        for (int i = 0; i < N; i++)
            search(t, 1 + rand() % INT_MAX);
        auto t1 = high_resolution_clock::now();
        double total = duration<double, micro>(t1 - t0).count();
        cout << "Размер=" << sz
            << "  элементов=" << elements
            << "  коэф.загр.=" << (double)elements / sz
            << "  среднее время поиска=" << total / N << " мкс\n";
        destroy(t);
    }
    cout << "\n";
}
int main() {
    setlocale(LC_CTYPE, "Rus");
    srand((unsigned)time(0));
    int sz;
    cout << "Размер таблицы (16 32 64): ";
    cin >> sz;
    if (sz <= 0) { cout << "Ошибка: размер должен быть > 0\n"; return 1; }
    HashTable* t = createTable(sz);
    int choice;
    do {
        cout << "\nМЕНЮ\n"
            << "1. Показать таблицу\n"
            << "2. Добавить\n"
            << "3. Найти\n"
            << "4. Удалить\n"
            << "5. Исследовать время\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        int phone;
        string fio;
        switch (choice) {
        case 1:
            print(t);
            break;
        case 2:
            cout << "Телефон (1-" << INT_MAX << "): ";
            cin >> phone;
            if (phone < 1 || phone > INT_MAX) {
                cout << "Ошибка: телефон вне диапазона\n"; break;
            }
            cin.ignore();
            cout << "ФИО: ";
            getline(cin, fio);
            if (fio.empty()) { cout << "Ошибка: ФИО пустое\n"; break; }
            insert(t, phone, fio);
            cout << "Добавлено\n";
            break;
        case 3:
            cout << "Телефон для поиска: ";
            cin >> phone;
            {
                Node* found = search(t, phone);
                cout << (found ? "Найдено: " + found->fio : "Не найдено") << "\n";
            }
            break;
        case 4:
            cout << "Телефон для удаления: ";
            cin >> phone;
            cout << (remove(t, phone) ? "Удалено" : "Не найдено") << "\n";
            break;
        case 5:
            research();
            break;
        case 0:
            break;
        default:
            cout << "Неверный выбор\n";
        }
        if (choice != 0) system("pause");
    } while (choice != 0);
    destroy(t);
    return 0;
}
