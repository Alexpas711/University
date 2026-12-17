#include "latin.h"

void latin() {
    char uppercaseLetterLatin='/0';
    char lowercaseLetterLatin='/0';

    while (true) {
        cout << "Введите вторую прописную латинскую букву вашей фамилии (выход &): " << endl;
        cin >> uppercaseLetterLatin;

        if (uppercaseLetterLatin == '&') {
            cout << "Выход из программы" << endl;
            break;
        }

        if (uppercaseLetterLatin >= 'A' && uppercaseLetterLatin <= 'Z') {
            cout << "Введите вторую строчную латинскую букву вашей фамилии (выход &): " << endl;
            cin >> lowercaseLetterLatin;

            if (lowercaseLetterLatin == '&') {
                cout << "Выход из программы" << endl;
                break;
            }

            if (lowercaseLetterLatin >= 'a' && lowercaseLetterLatin <= 'z') {
                if (lowercaseLetterLatin - uppercaseLetterLatin == 32) {
                    cout << "Разница значений кодов букв: "
                         << lowercaseLetterLatin - uppercaseLetterLatin << endl;
                }
                else {
                    cout << "Ошибка: буквы не соответствуют прописной и строчной форме одной и той же" << endl;
                }
            }
            else {
                cout << "Ошибка: введённый символ не является строчной латинской буквой" << endl;
            }
        }
        else {
            cout << "Ошибка: введённый символ не является прописной латинской буквой" << endl;
        }
    }
}