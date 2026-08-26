#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

struct Node {
    char data;
    Node* next;
};

Node* head = nullptr;

void pushBack(char value) {
    Node* newNode = new Node{ value, nullptr };
    if (!head) { head = newNode; return; }
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = newNode;
}

void deleteNode(char value) {
    if (!head) { cout << "Список пуст.\n"; return; }
    if (head->data == value) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
        cout << "Удалено.\n";
        return;
    }
    Node* cur = head;
    while (cur->next && cur->next->data != value)
        cur = cur->next;
    if (cur->next) {
        Node* tmp = cur->next;
        cur->next = cur->next->next;
        delete tmp;
        cout << "Удалено.\n";
    }
    else {
        cout << "Символ не найден.\n";
    }
}

void printList() {
    if (!head) { cout << "Список пуст.\n"; return; }
    Node* cur = head;
    while (cur) {
        cout << cur->data << " -> ";
        cur = cur->next;
    }
    cout << "NULL\n";
}

void searchSymbol() {
    char c;
    cout << "Введите символ для поиска: "; cin >> c;
    Node* cur = head;
    Node* prev = nullptr;
    bool found = false;
    while (cur) {
        if (cur->data == c) {
            cout << "Найден: " << cur->data;
            if (prev)
                cout << ", предыдущий: " << prev->data;
            else
                cout << " (предыдущего нет — начало списка)";
            cout << "\n";
            found = true;
        }
        prev = cur;
        cur = cur->next;
    }
    if (!found) cout << "Символ не найден.\n";
}

void saveToFile() {
    ofstream f("list.txt");
    Node* cur = head;
    while (cur) {
        f << cur->data << "\n";
        cur = cur->next;
    }
    f.close();
    cout << "Сохранено в list.txt\n";
}

void loadFromFile() {
    ifstream f("list.txt");
    if (!f) { cout << "Файл не найден.\n"; return; }
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
    char c;
    while (f >> c) pushBack(c);
    f.close();
    cout << "Загружено из файла.\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    do {
        cout << "\n=== Список символов ===\n"
            << "1. Добавить символ\n"
            << "2. Удалить символ\n"
            << "3. Поиск символа\n"
            << "4. Вывести список\n"
            << "5. Сохранить в файл\n"
            << "6. Загрузить из файла\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        switch (choice) {
        case 1: {
            char c;
            cout << "Введите символ: "; cin >> c;
            pushBack(c);
            break;
        }
        case 2: {
            char c;
            cout << "Введите символ для удаления: "; cin >> c;
            deleteNode(c);
            break;
        }
        case 3: searchSymbol(); break;
        case 4: printList();    break;
        case 5: saveToFile();   break;
        case 6: loadFromFile(); break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);
    return 0;
}