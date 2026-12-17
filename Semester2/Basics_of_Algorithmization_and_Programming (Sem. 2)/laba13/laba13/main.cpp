#include "Heap.h"
#include <iostream>
using namespace std;

// Функция сравнения для элементов типа AAA
heap::CMP cmpAAA(void* a1, void* a2) {
#define A1 ((AAA*)a1)
#define A2 ((AAA*)a2)
    heap::CMP rc = heap::EQUAL;
    if (A1->x > A2->x)  rc = heap::GREAT;  // a1 больше a2
    else if (A2->x > A1->x) rc = heap::LESS;   // a1 меньше a2
    return rc;
#undef A2
#undef A1
}

int main() {
    setlocale(LC_ALL, "rus");
    int k, choice;

    heap::Heap h1 = *heap::create(30, cmpAAA);
    heap::H


    for (int v : {5, 15, 25}) {
        AAA* a = new AAA; a->x = v; h2.insert(a);
    }

    for (;;) {
        cout << "1 - вывод кучи на экран" << endl;
        cout << "2 - добавить элемент" << endl;
        cout << "3 - удалить максимальный элемент" << endl;
        cout << "4 - удалить минимальный элемент" << endl; 
        cout << "5 - удалить элемент по индексу" << endl; 
        cout << "6 - объединить с h2 {5,15,25}" << endl; 
        cout << "0 - выход" << endl;
        cout << "сделайте выбор: ";
        cin >> choice;

        switch (choice) {
        case 0: exit(0);

        case 1:
            h1.scan(0);
            break;

        case 2: {
            AAA* a = new AAA;
            cout << "введите ключ: ";
            cin >> k;
            a->x = k;
            h1.insert(a);
            break;
        }

        case 3:
            h1.extractMax();              // Удалить максимум (корень)
            break;

        case 4:                           // НОВОЕ: extractMin
            if (void* mn = h1.extractMin()) {
                cout << "Удалён минимальный элемент: " << ((AAA*)mn)->x << endl;
            }
            else {
                cout << "Куча пуста!" << endl;
            }
            break;

        case 5:                           // НОВОЕ: extractI
            cout << "введите индекс (0.." << h1.size - 1 << "): ";
            cin >> k;
            if (void* el = h1.extractI(k)) {
                cout << "Удалён элемент [" << k << "] = " << ((AAA*)el)->x << endl;
            }
            else {
                cout << "Некорректный индекс или куча пуста!" << endl;
            }
            break;

        case 6:                           
            h1.unionHeap(h2);
            cout << "Кучи объединены. Текущее содержимое:" << endl;
            h1.scan(0);
            break;

        default:
            cout << endl << "Введена неверная команда!" << endl;
        }
    }
    return 0;
}
