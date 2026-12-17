#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    int k = 0, m, C[100], B[100], k1 = 0, k2 = 0, k3 = 0;
    srand((unsigned)time(NULL));
    cout << "Введите размер массива";
    cin >> m;
    for (k = 0; k < m; k++)
    {
        *(C + k) = rand() % 99;
        *(B + k) = rand() % 99;
        cout << *(C + k) << "    " << *(B + k) << endl;
        if (*(C + k) == *(B + k)) k1++;
        if (*(C + k) > *(B + k)) k2++;
        if (*(C + k) < *(B + k)) k3++;
    }
    cout << "k1=" << k1 << endl;
    cout << "k2=" << k2 << endl;
    cout << "k3=" << k3 << endl;
}