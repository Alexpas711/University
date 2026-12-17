#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    unsigned int A;
    unsigned int B;
    int p = 0, q = 0, n = 0, m = 0;
    char tmp[33];
    cout << "Введите А:";
    cin >> A;
    cout << "Введите n:";
    cin >> n;
    cout << "Введите p:";
    cin >> p;
    cout << "Введите B:";
    cin >> B;
    cout << "Введите m:";
    cin >> m;
    cout << "Введите q:";
    cin >> q;
    unsigned int maskA = ((1 << n) - 1) << (p - n);
    A &= ~maskA;
    _itoa_s(A, tmp, 2);
    cout << "A=" << tmp << endl;
    unsigned int maskB = ((1 << m) - 1) << q;
    B &= ~maskB;
    _itoa_s(B, tmp, 2);
    cout << "B=" << tmp << endl;
}