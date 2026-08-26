#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = nullptr;

void pushBack(int val) {
    Node* newNode = new Node{ val, nullptr };
    if (!head) { head = newNode; return; }
    Node* p = head;
    while (p->next) 
        p = p->next;
    p->next = newNode;
}

void print() {
    Node* p = head;
    int idx = 1;
    while (p) {
        cout << "[" << idx++ << "]=" << p->data;
        if (p->next) cout << "  ";
        p = p->next;
    }
    cout << "\n";
}

void deletes(int pos) {
    int delPos = pos - 2;


    Node* prev = head;
    for (int i = 1; i < delPos - 1; i++)
        prev = prev->next;

    Node* toDelete = prev->next;
    prev->next = toDelete->next;
    delete toDelete;
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    int choice;

    do {
        cout << "\n1 - Добавить\n2 - Удалить\n0 - Выход\nВыбор: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int val;
            cout << "Введите число: ";
            cin >> val;
            pushBack(val);
            print();
            break;
        }
        case 2: {
            int pos;
            cout << "Введите позицию: ";
            cin >> pos;
            deletes(pos);
            print();
            break;
        }
        }
    } while (choice != 0);

    return 0;
}