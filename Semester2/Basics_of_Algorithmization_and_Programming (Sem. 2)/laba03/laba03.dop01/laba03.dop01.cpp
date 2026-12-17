#include <iostream>
using namespace std;
char books[50][50];
static int sum = 0;

int main() {
    setlocale(LC_CTYPE, "Russian");
    while (true) {
        char name[50];      // локальная переменная для ввода названия
        register int id;          // регистровая переменная для ID (временное хранение)

        cout << "Введите название книги (или 0 для выхода): ";
        cin >> name;
        if (name[0] == '0' && name[1] == '\0') {
            break;
        }

        id = sum;

        int i = 0;
        while (name[i] != '\0') {
            books[id][i] = name[i];
            i++;
        }
        books[id][i] = '\0';
        sum++;
    }
    for (int i = 0; i < sum; i++) {
        cout << i << ": " << books[i] << endl;
    }
    cout << "Всего книг: " << sum << endl;
    return 0;
}
