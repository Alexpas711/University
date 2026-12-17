#include <iostream>
using namespace std;
#define MAX 100

int main()
{
    setlocale(LC_CTYPE, "Russian");
    int mas[MAX];
    int n;
    cout << "Введите n: ";
    cin >> n;
    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++)
        cin >> mas[i];
    int max = 0;
    int first = 1;

    for (int i = 0; i < n; i++)
    {
        int buff = 1;

        for (int j = 0; j < n; j++)
        {
            if (j == i) continue;
            buff *= mas[j];
        }

        if (first || buff > max)
        {
            max = buff;
            first = 0;
        }
    }
   cout << "max: " << max;
   return 0;
}