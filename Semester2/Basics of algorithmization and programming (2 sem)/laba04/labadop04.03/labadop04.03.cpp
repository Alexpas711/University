#include <iostream>
#include <fstream>
#include <string>
#include <regex>
using namespace std;

int main() {
    setlocale(LC_CTYPE, "Russian");
    ifstream file("FILE.txt");
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл!" << endl;
        return 1;
    }
    regex link(R"((https?://|www\.)[^\s]+)");
    string line;
    while (getline(file, line)) {
        smatch match;
        if (regex_search(line, match, link)) {
            cout << "Найдена ссылка: " << match[0] << endl;
        }
    }
    file.close();
}