#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

const int NAME_SIZE = 30;
const int CITY_SIZE = 20;

struct Node {
    char name[NAME_SIZE];
    char city[CITY_SIZE];
    Node* next;
    Node* prev;
};

Node* head = nullptr;
Node* tail = nullptr;

void pushBack(const char* name, const char* city) {
    Node* n = new Node;
    strncpy(n->name, name, NAME_SIZE);
    strncpy(n->city, city, CITY_SIZE);
    n->next = nullptr;
    n->prev = tail;
    if (tail) tail->next = n;
    else head = n;
    tail = n;
}

void deleteNode(Node* n) {
    if (!n) return;
    if (n->prev) n->prev->next = n->next;
    else head = n->next;
    if (n->next) n->next->prev = n->prev;
    else tail = n->prev;
    delete n;
}

void printList() {
    if (!head) { cout << "Список пуст.\n"; return; }
    Node* cur = head;
    int i = 1;
    while (cur) {
        cout << "[" << i++ << "] " << cur->name << " | " << cur->city << "\n";
        cur = cur->next;
    }
}

void printReverse() {
    if (!tail) { cout << "Список пуст.\n"; return; }
    Node* cur = tail;
    int i = 1;
    while (cur) {
        cout << "[" << i++ << "] " << cur->name << " | " << cur->city << "\n";
        cur = cur->prev;
    }
}

void searchByName() {
    char name[NAME_SIZE];
    cout << "Введите имя: "; cin.ignore(); cin.getline(name, NAME_SIZE);
    bool found = false;
    Node* cur = head;
    while (cur) {
        if (strcmp(cur->name, name) == 0) {
            cout << "Найден: " << cur->name << " | " << cur->city << "\n";
            found = true;
        }
        cur = cur->next;
    }
    if (!found) cout << "Не найден.\n";
}

void changeX(int idx) {
    Node* cur = head;
    int i = 1;
    while (cur && i < idx) {
        cur = cur->next;
        i++;
    }
    if (!cur) { cout << "Элемент с таким номером не существует.\n"; return; }

    char name[NAME_SIZE], city[CITY_SIZE];
    cout << "Новое имя: ";   cin.ignore(); cin.getline(name, NAME_SIZE);
    cout << "Новый город: "; cin.getline(city, CITY_SIZE);
    strncpy(cur->name, name, NAME_SIZE);
    strncpy(cur->city, city, CITY_SIZE);
    cout << "Элемент [" << idx << "] заменён.\n";
}

void saveToFile() {
    ofstream f("list.txt");
    Node* cur = head;
    while (cur) {
        f << cur->name << "\n" << cur->city << "\n";
        cur = cur->next;
    }
    f.close();
    cout << "Сохранено в list.txt\n";
}

void loadFromFile() {
    ifstream f("list.txt");
    if (!f) { cout << "Файл не найден.\n"; return; }
    while (head) deleteNode(head);
    char name[NAME_SIZE], city[CITY_SIZE];
    while (f.getline(name, NAME_SIZE) && f.getline(city, CITY_SIZE))
        pushBack(name, city);
    f.close();
    cout << "Загружено из файла.\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    do {
        cout << "\n=== Двусвязный список ===\n"
            << "1. Добавить элемент\n"
            << "2. Вывести список\n"
            << "3. Вывести в обратном порядке\n"
            << "4. Поиск по имени\n"
            << "5. Заменить i-й элемент\n"
            << "6. Сохранить в файл\n"
            << "7. Загрузить из файла\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        switch (choice) {
        case 1: {
            char name[NAME_SIZE], city[CITY_SIZE];
            cout << "Имя: ";   cin.ignore(); cin.getline(name, NAME_SIZE);
            cout << "Город: "; cin.getline(city, CITY_SIZE);
            pushBack(name, city);
            break;
        }
        case 2: printList();    break;
        case 3: printReverse(); break;
        case 4: searchByName(); break;
        case 5: {
            int idx;
            cout << "Номер элемента для замены: "; cin >> idx;
            changeX(idx);
            break;
        }
        case 6: saveToFile();   break;
        case 7: loadFromFile(); break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);
    return 0;
}