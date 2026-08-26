#include <iostream>
using namespace std;

struct Stack
{
    int data;
    Stack* next;
};

void push(int x, Stack*& myStk)
{
    Stack* e = new Stack;
    e->data = x;
    e->next = myStk;
    myStk = e;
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

    cout << endl;
}

void delete100(Stack*& myStk)
{
    if (myStk == NULL) {
        cout << "Стек пуст\n";
        return;
    }

    Stack* temp = NULL;
    bool removed = false;

    while (myStk != NULL)
    {
        int x = myStk->data;
        Stack* p = myStk;
        myStk = myStk->next;
        delete p;

        if (!removed && x > 100) {
            removed = true;  
            continue;         
        }

        push(x, temp);
    }

    while (temp != NULL)
    {
        int x = temp->data;
        Stack* p = temp;
        temp = temp->next;
        delete p;

        push(x, myStk);
    }

    if (removed)
        cout << "Первый элемент > 100 удалён.\n";
    else
        cout << "Элементов > 100 не найдено.\n";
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
        cout << "2 - Удалить первый элемент > 100\n";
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
            delete100(myStk);
            break;

        case 3:
            show(myStk);
            break;

        case 4:
            return 0;
        }
    }

    return 0;
}
