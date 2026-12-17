#include <iostream>
using namespace std;

int main() {
    unsigned int A;
    char tmp[33];
    setlocale(LC_CTYPE, "Russian");
    cout << "Введите А:";
    cin >> A;
    _itoa_s(A, tmp, 2);
    cout << "A - " << tmp << endl;
    unsigned int mask = 0b11111 << 3;
    _itoa_s(mask, tmp, 2);
    cout << "Маска А - " << tmp << endl;
    unsigned int result = A ^ mask;
    _itoa_s(result, tmp, 2);
    cout << "Результат: " << tmp << endl;
    return 0;
}