#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    int k = 0, n, A[100], B[100], k1 = 0, k2 = 0, k3 = 0;
    srand((unsigned)time(NULL));
    cout << "Введите размер массива";
    cin >> n;
    for (k = 0; k < n; k++)
    {
        *(A + k) = rand() % 99;
        *(B + k) = rand() % 99;
        cout << *(A + k) << "    " << *(B + k) << endl;
        if (*(A + k) == *(B + k)) k1++;
        if (*(A + k) > *(B + k)) k2++;
        if (*(A + k) < *(B + k)) k3++;
    }
    cout << "k1=" << k1 << endl;
    cout << "k2=" << k2 << endl;
    cout << "k3=" << k3 << endl;
}