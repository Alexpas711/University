#include <iostream>
using namespace std;

struct Queue {
    int value;
    Queue* next;
};

void intoFIFO(Queue* ph[], int v);
void scan(Queue* ph[]);
int fromFIFO(Queue* ph[]);

void main() {
    setlocale(LC_CTYPE, "Russian");
    Queue* ph[2];
    ph[0] = NULL;
    ph[1] = NULL;

    int choice, value;

    while (true) {
        cout << "\n1. Добавить число\n";
        cout << "2. Вывести очередь\n";
        cout << "3. Извлечь элемент\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введите число: ";
            cin >> value;
            intoFIFO(ph, value);
            cout << "Добавлено: " << value << "\n";
            break;

        case 2:
            scan(ph);
            break;

        case 3:
            if (ph[0] == NULL) {
                cout << "Очередь пуста\n";
            }
            else {
                int v = fromFIFO(ph);
                cout << "Извлечено: " << v << "\n";
            }
            break;

        case 0:
            cout << "Выход\n";
            return;

        default:
            cout << "Неверный выбор\n";
            break;
        }
    }
}

void intoFIFO(Queue* ph[], int v) {
    Queue* p = new Queue;
    p->value = v;
    p->next = NULL;

    if (ph[0] == NULL) {
        ph[0] = ph[1] = p;
    }
    else if (p->value > ph[0]->value) {
        p->next = ph[0];
        ph[0] = p;
    }
    else {
        Queue* number = ph[0];
        while (number->next != NULL && number->next->value >= p->value)
            number = number->next;
        p->next = number->next;
        number->next = p;
        if (p->next == NULL)
            ph[1] = p;
    }
}

void scan(Queue* ph[]) {
    if (ph[0] == NULL) {
        cout << "Очередь пуста\n";
        return;
    }
    cout << "Очередь: \n";
    for (Queue* p = ph[0]; p != NULL; p = p->next)
        cout << p->value << " ";
    cout << "\n";
}

int fromFIFO(Queue* ph[]) {
    if (ph[0] == NULL) return -1;
    Queue* q = ph[0];
    ph[0] = q->next;
    if (ph[0] == NULL) ph[1] = NULL;
    int v = q->value;
    delete q;
    return v;
}