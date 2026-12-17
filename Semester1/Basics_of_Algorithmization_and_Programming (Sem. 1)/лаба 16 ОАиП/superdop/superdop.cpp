#include <iostream>
using namespace std;

inline int square(int x) {
    return x * x;
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    int n;
    do {
    cout << "Введите число (закончить программу 1111): ";
    cin >> n;
    cout << "Квадрат числа: " << square(n) << endl;
    } while (n != 1111);
}
