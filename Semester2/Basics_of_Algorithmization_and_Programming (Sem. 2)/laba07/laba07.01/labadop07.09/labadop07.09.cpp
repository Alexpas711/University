#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

struct Node {
    double data;
    Node* next;
};

Node* head = nullptr;

void pushBack(double value) {
    Node* newNode = new Node{ value, nullptr };
    if (!head) { head = newNode; return; }
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = newNode;
}

void deleteNode(double value) {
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
        cout << "Элемент не найден.\n";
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


void calcAvgNegative() {
    double sum = 0;
    int cnt = 0;
    Node* cur = head;
    while (cur) {
        if (cur->data < 0) { sum += cur->data; cnt++; }
        cur = cur->next;
    }
    if (cnt == 0)
        cout << "Отрицательных элементов нет.\n";
    else
        cout << "Среднее значение отрицательных: " << sum / cnt << "\n";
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
    double val;
    while (f >> val) pushBack(val);
    f.close();
    cout << "Загружено из файла.\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    int choice;
    do {
        cout << "\n=== Список вещественных (вар. 12) ===\n"
            << "1. Добавить элемент\n"
            << "2. Удалить элемент\n"
            << "3. Среднее отрицательных\n"  
            << "4. Вывести список\n"
            << "5. Сохранить в файл\n"
            << "6. Загрузить из файла\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        switch (choice) {
        case 1: {
            double val;
            cout << "Введите число: "; cin >> val;
            pushBack(val);
            break;
        }
        case 2: {
            double val;
            cout << "Введите число для удаления: "; cin >> val;
            deleteNode(val);
            break;
        }
        case 3: calcAvgNegative(); break; 
        case 4: printList();       break;
        case 5: saveToFile();      break;
        case 6: loadFromFile();    break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);
    return 0;
}