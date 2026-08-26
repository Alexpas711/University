#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool check(const string& st) {
    stack<char> stack;
    for (char symbol : st) {
        if (symbol == '(' || symbol == '[' || symbol == '{') {
            stack.push(symbol);
        }
        else if (symbol == ')' || symbol == ']' || symbol == '}') {
            if (stack.empty()) return false;
            char top = stack.top();
            stack.pop();
            if (symbol == ')' && top != '(') 
                return false;
            if (symbol == ']' && top != '[')
                return false;
            if (symbol == '}' && top != '{')
                return false;
        }
    }
    return stack.empty();
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    string line;
    cout << "Введите строку: ";
    getline(cin, line);
    if (check(line)) {
        cout << "скобки расставлены верно" << endl;
    }
    else {
        cout << "скобки расставлены не верно" << endl;
    }
    return 0;
}