#include <iostream>
#include <deque>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n, k;
    cout << "Введите количество людей (n): ";
    cin >> n;
    cout << "Введите шаг (k): ";
    cin >> k;

    deque<int> dq;

    for (int i = 1; i <= n; i++) {
        dq.push_back(i);
    }

    cout << "\nНачальный круг: ";
    for (int x : dq) cout << x << " ";
    cout << "\n\n";

    while (dq.size() > 1) {

        for (int i = 0; i < k - 1; i++) {
            dq.push_back(dq.front());
            dq.pop_front();
        }

        cout << "Выбывает: " << dq.front() << "\n";
        dq.pop_front();

        cout << "Оставшиеся: ";
        for (int x : dq) cout << x << " ";
        cout << "\n\n";
    }

    cout << "Последний выживший: " << dq.front() << "\n";

    return 0;
}
