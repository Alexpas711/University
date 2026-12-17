#include <iostream>
using namespace std;

struct Queue {
    char symbol;
    Queue* next;
};

void pushsymbol(Queue* ph[], char ch);
void deletesymbol(Queue* ph[]);
void scansymbol(Queue* ph[]);

int main() {
    setlocale(LC_CTYPE, "Russian");

    Queue* ph1[2] = { NULL, NULL }; 
    Queue* ph2[2] = { NULL, NULL }; 

    char ch;
    cout << "Введите символы (0 для завершения):" << endl;

    while (cin.get(ch) && ch != '0') {
        if (ch == '\n') continue;

        if (ch >= 'A' && ch <= 'Z') {
            pushsymbol(ph1, (char)(ch + 32));
        }
        else if (ch >= 'a' && ch <= 'z') {
            pushsymbol(ph2, (char)(ch - 32));
        }
    }

    cout << "\nОчередь 1 (строчные из прописных): ";
    scansymbol(ph1);

    cout << "Очередь 2 (прописные из строчных): ";
    scansymbol(ph2);

    cout << "\nУдаляем из очереди 1: ";
    while (ph1[0] != NULL) {
        cout << ph1[0]->symbol << " ";
        deletesymbol(ph1);
    }

    cout << "\nУдаляем из очереди 2: ";
    while (ph2[0] != NULL) {
        cout << ph2[0]->symbol << " ";
        deletesymbol(ph2);
    }

    cout << endl;
    return 0;
}

void pushsymbol(Queue* ph[], char ch) {
    Queue* p = new Queue;
    p->symbol = ch;
    p->next = NULL;

    if (ph[0] == NULL)
        ph[0] = ph[1] = p;      
    else {
        ph[1]->next = p;
        ph[1] = p;
    }
}

void deletesymbol(Queue* ph[]) {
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

void scansymbol(Queue* ph[]) {
    if (ph[0] == NULL) {
        cout << "[пуста]" << endl;
        return;
    }
    for (Queue* p = ph[0]; p != NULL; p = p->next)
        cout << p->symbol << ' ';
    cout << endl;
}