#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Russian");
    int k;
    cout << "Введите возраст" << endl;
    cin >> k;
    if (k == 1)
        cout << "Мне " << k << " год";
    else
        (1<k && k<5)? cout << "Мне " << k << " года": cout << "Мне " << k << " лет";
            
    return 0;
}
