#include <iostream>
using namespace std;

struct Stack
{
    int data;
    Stack* next;
};

int getSum(Stack* myStk)
{
    int sum = 0;
    Stack* p = myStk;
    while (p != NULL)
    {
        sum += p->data;
        p = p->next;
    }
    return sum;
}

int getSize(Stack* myStk)
{
    int count = 0;
    Stack* p = myStk;
    while (p != NULL)
    {
        count++;
        p = p->next;
    }
    return count;
}

void push(int x, Stack*& myStk)
{
    if (getSize(myStk) >= 10)
    {
        cout << "Ошибка: стек переполнен (максимум 10 элементов).\n";
        return;
    }
    if (getSum(myStk) + x >= 12)
    {
        cout << "Ошибка: сумма элементов превысит 12. Добавление невозможно.\n";
        return;
    }

    Stack* e = new Stack;
    e->data = x;
    e->next = myStk;
    myStk = e;
    cout << "Элемент " << x << " добавлен\n";
    cout << "Сумма:" << getSum(myStk) << "\n";
    cout << "Размер: " << getSize(myStk) << "\n";
}

void show(Stack* myStk)
{
    if (myStk == NULL) {
        cout << "Стек пуст\n";
        return;
    }
    cout << "Стек: ";
    Stack* p = myStk;
    while (p != NULL)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << "\nСумма: " << getSum(myStk) << ", размер: " << getSize(myStk) << "\n";
}

int main()
{
    setlocale(LC_ALL, "Rus");
    int choice;
    int x;
    Stack* myStk = NULL;

    for (;;)
    {
        cout << "\nВыберите команду:\n";
        cout << "1 - Добавление элемента в стек\n";
        cout << "3 - Вывести стек\n";
        cout << "4 - Выход\n";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Введите число: ";
            cin >> x;
            push(x, myStk);
            break;
        case 2:
            show(myStk);
            break;
        case 3:
            return 0;
        }
    }
    return 0;
}