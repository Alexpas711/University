#include <iostream>
using namespace std;

int* ppp1(int* A, int& n);
int& ppp2(int** C, int a, int& sum);

void main()
{
    setlocale(LC_CTYPE, "Russian");

    int choice;
    cout << "Выберите задание: " << endl;
    cout << "1 - Удалить нечетные элементы массива " << endl;
    cout << "2 - Сумма строк квадратной матрицы без отрицательных элементов" << endl;
    cin >> choice;

    switch (choice)
    {
    case 1:
    {
        int n;
        cout << "Введите размер массива: ";
        cin >> n;

        int* A = new int[n];
        cout << "Введите элементы массива: ";
        for (int i = 0; i < n; i++)
            cin >> A[i];

        A = ppp1(A, n);

        cout << "Результат: ";
        for (int i = 0; i < n; i++)
            cout << A[i] << " ";
        cout << endl;

        delete[] A;
        break;
    }

    case 2:
    {
        int a;
        cout << "Введите размер квадратной матрицы: ";
        cin >> a;

        int** C = new int* [a];
        for (int i = 0; i < a; i++)
            C[i] = new int[a];

        cout << "Введите элементы матрицы: ";
        for (int i = 0; i < a; i++)
            for (int j = 0; j < a; j++)
                cin >> C[i][j];

        int sum = 0;
        int& rez = ppp2(C, a, sum);

        cout << "Результат: " << rez << endl;

        for (int i = 0; i < a; i++)
            delete[] C[i];
        delete[] C;

        break;
    }

    default:
        cout << "Неверный выбор" << endl;
    }
}


int* ppp1(int* A, int& n)
{
    int con = 0;

    for (int i = 0; i < n; i++)
        if (A[i] % 2 == 0)
            con++;

    int* A1 = new int[con];

    for (int i = 0, j = 0; i < n; i++)
        if (A[i] % 2 == 0)
            A1[j++] = A[i];

    n = con;
    return A1;
}


int& ppp2(int** C, int a, int& sum)
{
    sum = 0;
    bool Z1 = false;
    for (int i = 0; i < a; i++)
        for (int j = 0; j < a; j++)
            if (C[i][j] < 0)
                Z1 = true;
    if (Z1)
        return sum;
    for (int i = 0; i < a; i++)
    {
        bool Z2 = false;
        for (int j = 0; j < a; j++)
            if (C[i][j] < 0)
                Z2 = true;
        if (!Z2)
            for (int j = 0; j < a; j++)
                sum += C[i][j];
    }
    return sum;
}
