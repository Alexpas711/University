#include <iostream>
using namespace std;
void bsearch(long long l, long long r, short& chc, int& number, long long buff[], long& numberbuff) {
    if (l > r) {
        cout << "Ошибка" << endl;
        return;
    }
    long long X = (l + r) / 2;
    buff[numberbuff] = X;
    numberbuff++;
    cout << "Мой вариант: " << X << endl;
    cout << "1 - мало" << endl;
    cout << "2 - много" << endl;
    cout << "3 - угадал" << endl;
    cin >> chc;
    number++;
    if (chc == 1) {
        bsearch(X + 1, r, chc, number, buff, numberbuff);
        return;
    }
    if (chc == 2) {
        bsearch(l, X, chc, number, buff, numberbuff);
        return;
    }
    if (chc == 3) {
        cout << "Ответ: " << X << endl;
        cout << "Количество шагов: " << number - 1 << endl;
        return;
    }
    cout << "Ошибка ввода" << endl;
}
int main() {
    setlocale(LC_ALL, "Russian");
    cout << "Введите число N: ";
    long long N;
    cin >> N;

    if (N <= 0) {
        cout << "Число должно быть больше нуля";
        return 1;
    }
    short chc = 0;
    int number = 1;
    long long buff[200];
    long numberbuff = 1;
    bsearch(1, N, chc, number, buff, numberbuff);
    cout << "Шаги бинарного поиска:" << endl;
    for (int i = 1; i < numberbuff; i++) {
        cout << buff[i] << endl;
    }
    cout << "---------------------------" << endl;
    long long temp = N;
    int maxSteps = 0;
    while (temp > 1) {
        temp = (temp + 1) / 2;
        maxSteps++;
    }
    bool tf = maxSteps < (numberbuff - 1);
    if (tf) {
        cout << N << "\n";
        for (int i = 1; i < numberbuff; i++) {
            cout << buff[i] << "\n";
        }
        cout << "Максимальное количество шагов = " << numberbuff - 1;
        cout << "\n==============================\n";
    }
    else {
        temp = N;
        cout << temp << endl;
        while ((temp / 2) != 0) {
            if (temp % 2 == 1) temp = (temp + 1) / 2;
            else temp /= 2;
            cout << temp << "\n";
        }
        cout << "Максимальное количество шагов = " << maxSteps << endl;
    }
    return 0;
}
