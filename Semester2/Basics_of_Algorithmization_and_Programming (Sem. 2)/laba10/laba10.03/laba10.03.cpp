#include <iostream>
#include <deque>
#include <string>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    string s;
    cout << "Введите строку: ";
    cin >> s;

    deque<char> dq;

    for (char c : s) {
        dq.push_back(c);
    }

    bool isPalindrome = true;

    while (dq.size() > 1) {
        if (dq.front() == dq.back()) {
            dq.pop_front();
            dq.pop_back();
        }
        else {
            isPalindrome = false;
            break;
        }
    }

    if (isPalindrome)
        cout << "Строка является палиндромом\n";
    else
        cout << "Строка НЕ является палиндромом\n";

    return 0;
}
