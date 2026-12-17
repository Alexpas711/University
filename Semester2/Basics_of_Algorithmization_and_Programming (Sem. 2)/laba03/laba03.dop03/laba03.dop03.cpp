#include <iostream>
using namespace std;
float buff[50][2];

static float valuta = 2.89;  // пример курса USD → RUB

int main() {
    setlocale(LC_CTYPE, "Russian");
    int number = 0;
    while (true) {
        float sum;          
        register float ttt;   
        cout << "\nВведите сумму в USD (0 для выхода): ";
        cin >> sum;
        if (sum == 0)
            break;
        ttt = sum * valuta;
        buff[number][0] = sum;
        buff[number][1] = ttt;
        number++;

        cout << "Результат в BUN: " << ttt << "\n";
    }

    for (int i = 0; i < number; i++) {
        std::cout << buff[i][0] << " USD = " << buff[i][1] << " BUN\n";
    }
    return 0;
}
