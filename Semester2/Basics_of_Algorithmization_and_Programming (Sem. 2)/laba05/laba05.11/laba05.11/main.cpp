#include <iostream>
#include "mathlib11.h"
using namespace std;

int main() {
    setlocale(LC_CTYPE, "Russian");
    int n, m;
    cout << "Введите число: ";
    cin >> n;
    cout << "Введите степень: ";
    cin >> m;
    cout << "Факториал " << n << " = " << MathLib11::factorial(n) << endl;
    cout << "Число " << n << " простое: " << (MathLib11::simple(n) ? "Да" : "Нет") << endl;
    cout << "Число " << n << " в степени " << m << ": " << MathLib11::powpow(n, m) << endl;
    return 0;
}