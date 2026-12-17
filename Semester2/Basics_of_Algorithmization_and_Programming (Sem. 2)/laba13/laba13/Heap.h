#pragma once

struct AAA {
    int x;
    void print();
};

namespace heap {

    enum CMP {
        LESS = -1, EQUAL = 0, GREAT = 1
    };

    struct Heap {
        int   size;
        int   maxSize;
        void** storage;                   // Массив указателей на элементы кучи
        CMP(*compare)(void*, void*);     // Функция сравнения двух элементов

        // Конструктор: создаёт кучу заданного максимального размера
        Heap(int maxsize, CMP(*f)(void*, void*)) {
            size = 0;
            storage = new void* [maxSize = maxsize];
            compare = f;
        };

        int  left(int ix);   // Индекс левого  потомка узла ix
        int  right(int ix);   // Индекс правого потомка узла ix
        int  parent(int ix);   // Индекс родителя узла ix

        bool isFull() const { return (size >= maxSize); };
        bool isEmpty() const { return (size <= 0); };

        bool isLess(void* x1, void* x2) const { return compare(x1, x2) == LESS; };
        bool isGreat(void* x1, void* x2) const { return compare(x1, x2) == GREAT; };
        bool isEqual(void* x1, void* x2) const { return compare(x1, x2) == EQUAL; };

        void  swap(int i, int j);   // Поменять элементы местами
        void  heapify(int ix);         // Просеивание вниз от узла ix
        void  insert(void* x);        // Вставить новый элемент
        void* extractMax();               // Удалить и вернуть максимальный элемент
        void  scan(int i) const;    // Вывод содержимого кучи на экран

        // ─── Новые функции (Задание 5) ─────────────────────────────
        void* extractMin();               // Удалить и вернуть минимальный элемент
        void* extractI(int i);            // Удалить и вернуть элемент с индексом i
        void  unionHeap(Heap& other);     // Объединить с другой кучей
    };
    Heap* create(int maxsize, CMP(*f)(void*, void*));
};
