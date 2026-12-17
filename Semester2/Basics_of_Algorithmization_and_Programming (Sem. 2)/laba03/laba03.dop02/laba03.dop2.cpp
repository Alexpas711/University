#include <iostream>
using namespace std;
int candidat;
const int number = 10;
static int votes[number];

int main() {
    setlocale(LC_CTYPE, "Russian");
    cout << "Введите количество кандидатов: \n";
    cin >> candidat;
    if (candidat < 1 || candidat > number) {
        cout << "Некорректный ввод\n";
        return 1;
    }

    for (int i = 0; i < candidat; i++) {
        votes[i] = 0;
    }
    int choice; 

    cout << "Введите номер кандидата: \n";

    while (1) {
        cout << "Ваш выбор: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice >= 1 && choice <= candidat) {
            votes[choice - 1]++;
        }
        else {
            cout << "Неверный номер кандидата!\n";
        }
    }

    register int max = -1; 
    int win = -1;

    for (int i = 0; i < candidat; i++) {
        if (votes[i] > max) {
            max = votes[i];
            win = i;
        }
    }

    cout << "Результаты голосования:\n";
    for (int i = 0; i < candidat; i++) {
        cout << "Кандидат " << i + 1 << " набрал баллов: " << votes[i] << endl;
    }

    printf("\nПобедитель: кандидат %d с %d голосами.\n", win + 1, max);
    cout << "Кандидат " << win + 1 << " победил с количеством баллов: " << max << endl;
    return 0;
}
