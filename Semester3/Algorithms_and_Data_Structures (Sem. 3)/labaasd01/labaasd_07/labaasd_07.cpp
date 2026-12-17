#include <iostream>
using namespace std;
int steps = 0;

void hanoi(int N, int from, int to, int aux) {
    if (N > 1) {
        hanoi(N - 1, from, aux, to);
        cout << "Переместить диск " << N << " c " << from << " на " << to << " стержень" << endl;
        steps++;
        hanoi(N - 1, aux, to, from);
    }
    else {
        cout << "Переместить диск 1 с " << from << " на " << to << " стержень" << endl;
        steps++;
    }
}

int main() {
    setlocale(LC_CTYPE, "rus");
    int N, k, start;

    cout << "Введите количество дисков: ";
    cin >> N;

    cout << "Введите количество стержней: ";
    cin >> k;

    cout << "Введите начальную позицию: ";
    cin >> start;

    if (N < 1) {
        cout << "Ошибка ввода";
        return 1;
    }

    if (k < 3 || k > 3) {
        cout << "Ошибка ввода";
        return 1;
    }

    if (start < 1 || start > 3) {
        cout << "Ошибка ввода";
        return 1;
    }
    
    else {
        int end = 6 - start - (start == 1 ? 3 : 1);
        int mid = 6 - start - end;
        hanoi(N, start, end, mid);
        cout << "Количество шагов: " << steps;
    }
}