#include <iostream>
#include <string>
using namespace std;

unsigned int Hash(const string& s) {
    unsigned int h = 0;
    for (char c : s) {
        h += (unsigned char)c;   // добавляем код символа
    }
    return h;
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    string fio = "Пасевич Алексей Викторович";

    unsigned int h = Hash(fio);

    cout << "Строка: " << fio << endl;
    cout << "Хеш = " << h << endl;

    return 0;
}
