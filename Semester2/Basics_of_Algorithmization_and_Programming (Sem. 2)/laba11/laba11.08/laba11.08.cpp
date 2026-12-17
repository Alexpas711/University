#include <iostream>
using namespace std;

struct Queue {
    int data;
    Queue* next;
};

void pushElement(Queue* ph[], int val);
void deleteElement(Queue* ph[]);
void printQueue(Queue* ph[]);
int sizeQueue(Queue* ph[]);
bool deleteFirstNegative(Queue* ph[]);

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
    cout << "Размер очереди: " << sizeQueue(ph) << endl;

    if (deleteFirstNegative(ph)) {
        cout << "\nПервый отрицательный элемент удалён." << endl;
        cout << "Очередь после удаления: ";
        printQueue(ph);
        cout << "Размер очереди: " << sizeQueue(ph) << endl;
    }
    else {
        cout << "\nОтрицательных элементов в очереди нет." << endl;
    }

    cout << "\nУдаляем все элементы: ";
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

int sizeQueue(Queue* ph[]) {
    int count = 0;
    for (Queue* p = ph[0]; p != NULL; p = p->next)
        count++;
    return count;
}

bool deleteFirstNegative(Queue* ph[]) {
    if (ph[0] == NULL) return false;

    if (ph[0]->data < 0) {
        deleteElement(ph);
        return true;
    }

    Queue* prev = ph[0];
    Queue* curr = ph[0]->next;

    while (curr != NULL) {
        if (curr->data < 0) {
            prev->next = curr->next;  

            if (curr == ph[1])      
                ph[1] = prev;

            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;                     
}