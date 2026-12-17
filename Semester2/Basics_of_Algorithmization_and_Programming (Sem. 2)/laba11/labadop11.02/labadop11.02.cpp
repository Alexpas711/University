#include <iostream>
using namespace std;

struct Queue {
    int data;
    Queue* next;
};

void pushElement(Queue* ph[], int val);
void deleteElement(Queue* ph[]);
void printQueue(Queue* ph[]);
int countBetweenMinMax(Queue* ph[]);

int main() {
    setlocale(LC_CTYPE, "Russian");

    Queue* ph[2] = { NULL, NULL };
    int n, val;

    cout << "Введите количество элементов: ";
    cin >> n;

    cout << "Введите элементы:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> val;
        pushElement(ph, val);
    }

    cout << "\nОчередь: ";
    printQueue(ph);

    int result = countBetweenMinMax(ph);
    if (result == -1)
        cout << "Максимум и минимум — один элемент, между ними ничего нет." << endl;
    else
        cout << "Количество элементов между min и max: " << result << endl;

    cout << "\nУдаляем элементы из очереди: ";
    while (ph[0] != NULL) {
        cout << ph[0]->data << " ";
        deleteElement(ph);
    }
    cout << endl;

    return 0;
}

void pushElement(Queue* ph[], int val) {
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

int countBetweenMinMax(Queue* ph[]) {
    if (ph[0] == NULL) return 0;

    int minVal = ph[0]->data;
    int maxVal = ph[0]->data;

    for (Queue* p = ph[0]; p != NULL; p = p->next) {
        if (p->data < minVal) minVal = p->data;
        if (p->data > maxVal) maxVal = p->data;
    }

    int posMin = -1, posMax = -1, idx = 0;

    for (Queue* p = ph[0]; p != NULL; p = p->next, idx++) {
        if (p->data == minVal && posMin == -1) posMin = idx;
        if (p->data == maxVal && posMax == -1) posMax = idx;
    }

    int left = min(posMin, posMax);
    int right = max(posMin, posMax);

    if (right - left <= 1)
        return -1;                

    return right - left - 1;
}