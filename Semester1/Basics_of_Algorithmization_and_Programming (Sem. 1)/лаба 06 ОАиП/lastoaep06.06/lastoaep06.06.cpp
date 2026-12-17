#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_CTYPE, "Russian");
    int s;
    cout << "Введите число";
    cin >> s;
    cout << "";
    while (s != 0)
    {
        int last;
        last = s % 10;
        if (last != 3 && last != 6) {
            cout << last;
        }
        s = s / 10;
    }
}
