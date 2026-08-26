#include "rus.h"

void rus() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_CTYPE, "Russian");

    unsigned char uppercaseLetterRus = 0;
    unsigned char lowercaseLetterRus = 0;

    while (true) {
        cout << "Введите вторую прописную русскую букву вашего имени (выход &): " << endl;
        cin >> uppercaseLetterRus;

        if (uppercaseLetterRus == '&') {
            cout << "Выход из программы" << endl;
            break;
        }

        if (uppercaseLetterRus >= 0xC0 && uppercaseLetterRus <= 0xDF) {
            cout << "Введите вторую строчную русскую букву вашего имени (выход &): " << endl;
            cin >> lowercaseLetterRus;

            if (lowercaseLetterRus == '&') {
                cout << "Выход из программы" << endl;
                break;
            }

            if (lowercaseLetterRus >= 0xE0 && lowercaseLetterRus <= 0xFF) {
                if (lowercaseLetterRus - uppercaseLetterRus == 32) {
                    cout << "Разница значений кодов букв: "
                        << static_cast<int>(lowercaseLetterRus - uppercaseLetterRus) << endl;
                }
                else {
                    cout << "Ошибка: буквы не соответствуют прописной и строчной форме одной и той же" << endl;
                }
            }
            else {
                cout << "Ошибка: введённый символ не является строчной русской буквой" << endl;
            }
        }
        else {
            cout << "Ошибка: введённый символ не является прописной русской буквой" << endl;
        }
    }
}