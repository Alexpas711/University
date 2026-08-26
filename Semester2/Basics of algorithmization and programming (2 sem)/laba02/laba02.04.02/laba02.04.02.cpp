#include <iostream>
#include <fstream>
using namespace std;

void write(char* buff) {
    ofstream fout("FILE1.txt");
    fout << buff;
    fout.close();
}
void read(char* buff1) {
    ifstream fin("FILE1.txt");
    fin.getline(buff1, 200);
    fin.close();
}
int main() {
    setlocale(LC_ALL, "Russian");

    char buff[200];
    cout << "Введите строку: ";
    cin.getline(buff, 200);

    write(buff);

    char buff1[200];
    read(buff1);

    int max = 0;
    int letter = 0;

    int i = 0;

    while (buff1[i] != '\0') {

        while (buff1[i] == ' ')
            i++;

        if (buff1[i] == '\0')
            break;

        int pletter = i;
        int len = 0;

        while (buff1[i] != ' ' && buff1[i] != '\0') {
            len++;
            i++;
        }

        if (len > max) {
            max = len;
            letter = pletter;
        }
    }

    cout << "Самое длинное слово: ";
    for (int k = 0; k < max; k++)
        cout << buff1[letter + k];

    cout << endl;

    return 0;
}
