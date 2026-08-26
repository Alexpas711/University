#include <iostream>
using namespace std;

struct Stack
{
    int data;
    Stack* next;
};

// Добавление элемента в стек
void push(int x, Stack*& myStk)
{
    Stack* e = new Stack;
    e->data = x;
    e->next = myStk;
    myStk = e;
}

// Вывод стека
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


int count(Stack*& myStk)
{
    if (myStk == NULL) {
        cout << "Стек пуст\n";
        return 0;
    }

    Stack* temp = NULL;     
    Stack* checked = NULL; 

    int repeatedCount = 0;

    while (myStk != NULL)
    {
        int x = myStk->data;
        Stack* p = myStk;
        myStk = myStk->next;
        delete p;

        push(x, temp);
    }

    while (temp != NULL)
    {
        int x = temp->data;

        bool alreadyChecked = false;
        Stack* c = checked;
        while (c != NULL)
        {
            if (c->data == x) {
                alreadyChecked = true;
                break;
            }
            c = c->next;
        }

        if (!alreadyChecked)
        {
            int count = 0;

            Stack* t2 = temp;
            while (t2 != NULL)
            {
                if (t2->data == x)
                    count++;
                t2 = t2->next;
            }

            if (count > 1)
                repeatedCount++;

            push(x, checked); 
        }

        Stack* p = temp;
        temp = temp->next;
        delete p;

        push(x, myStk);
    }

    return repeatedCount;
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
        cout << "2 - Подсчитать количество повторяющихся элементов\n";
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
        {
            int r = count(myStk);
            cout << "Количество элементов, которые повторяются: " << r << endl;
            break;
        }

        case 3:
            show(myStk);
            break;

        case 4:
            return 0;
        }
    }

    return 0;
}
