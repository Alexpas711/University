#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    int k = 0, n, A[100], B[100], k1 = 0, k2 = 0, t = 0;
    srand((unsigned)time(NULL));
    cout << "Введите размер массива";
    cin >> n;
    cout << "Введите t: ";
    cin >> t;
    for (k = 0; k < n; k++)
    {
        *(A + k) = rand() % 99;
        *(B + k) = rand() % 99;
        if (*(A + k) < t) k1++;
        if (*(B + k) < t) k2++;
    }
    for (k = 0; k < n; k++)
    {
        if (k1 > k2) cout << *(A + k) << "    " << *(B + k) << endl;
        if (k1 < k2) cout << *(B + k) << "    " << *(A + k) << endl;
    }
}