#include <iostream>
using namespace std;

struct Queue {
    double data;
    Queue* next;
};

void pushElement(Queue* ph[], double val);
void deleteElement(Queue* ph[]);
void printQueue(Queue* ph[]);
void splitQueue(Queue* ph[], Queue* pos[], Queue* neg[]);

int main() {
    setlocale(LC_CTYPE, "Russian");

    Queue* ph[2] = { NULL, NULL };  
    Queue* pos[2] = { NULL, NULL };  
    Queue* neg[2] = { NULL, NULL };  

    int n;
    double val;

    cout << "Введите количество элементов: ";
    cin >> n;

    cout << "Введите элементы:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> val;
        pushElement(ph, val);
    }

    cout << "\nИсходная очередь:      ";
    printQueue(ph);

    splitQueue(ph, pos, neg);

    cout << "Положительные числа:   ";
    printQueue(pos);

    cout << "Отрицательные числа:   ";
    printQueue(neg);

    cout << "\nУдаляем исходную очередь: ";
    while (ph[0] != NULL) {
        cout << ph[0]->data << " ";
        deleteElement(ph);
    }

    cout << "\nУдаляем положительные:    ";
    while (pos[0] != NULL) {
        cout << pos[0]->data << " ";
        deleteElement(pos);
    }

    cout << "\nУдаляем отрицательные:    ";
    while (neg[0] != NULL) {
        cout << neg[0]->data << " ";
        deleteElement(neg);
    }

    cout << endl;
    return 0;
}

void pushElement(Queue* ph[], double val) {
    Queue* p = new Queue;
    p->data = val;
    p->next = NULL;

    if (ph[0] == NULL)
        ph[0] = ph[1] = p;        
    else {
        ph[1]->next = p;
        ph[1] = p;
    }
}

void deleteElement(Queue* ph[]) {
    if (ph[0] == NULL) {
        cout << "Очередь пуста!" << endl;
        return;
    }
    Queue* temp = ph[0];
    ph[0] = ph[0]->next;
    if (ph[0] == NULL)
        ph[1] = NULL;          
    delete temp;
}

void printQueue(Queue* ph[]) {
    if (ph[0] == NULL) {
        cout << "[пуста]" << endl;
        return;
    }
    for (Queue* p = ph[0]; p != NULL; p = p->next)
        cout << p->data << ' ';
    cout << endl;
}

void splitQueue(Queue* ph[], Queue* pos[], Queue* neg[]) {
    for (Queue* p = ph[0]; p != NULL; p = p->next) {
        if (p->data > 0)
            pushElement(pos, p->data);
        else if (p->data < 0)
            pushElement(neg, p->data);
    }
}