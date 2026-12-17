#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    int k = 0, n, A[100], k1 = 0, k2 = 0, k3 = 0, i = 0;
    srand((unsigned)time(NULL));
    cout << "Введите размер массива: ";
    cin >> n;
    cout << "Введите k: ";
    cin >> k;
    for (i = 0; i < n; i++)
    {
        *(A + i) = rand() % 99;
        cout << *(A + i) << endl;
        if (*(A + i) == k) k1++;
        if (*(A + i) > k) k2++;
        if (*(A + i) < k) k3++;
    }
    cout << "k1=" << k1 << endl;
    cout << "k2=" << k2 << endl;
    cout << "k3=" << k3 << endl;
}