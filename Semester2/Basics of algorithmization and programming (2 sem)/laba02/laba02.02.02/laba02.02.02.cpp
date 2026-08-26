#include <iostream>
#include <fstream>
using namespace std;
void write(char* s) {
    ofstream fout("FILE1.txt");
    fout << s;
    fout.close();
}
void read(char* s) {
    ifstream fin("FILE1.txt");
    fin.getline(s, 200);
    fin.close();
}
int main() {
    setlocale(LC_ALL, "Russian");
    char buff[200];
    cout << "Введите группы цифр: ";
    cin.getline(buff, 200);
    write(buff);
    char buff1[200];
    read(buff1);
    int min = 999;
    int minS = 0;
    int i = 0;
    while (buff1[i] != '\0') {
        while (buff1[i] == ' ')
            i++;
        if (buff1[i] == '\0')
            break;
        int start = i;
        int number = 0;
        while (buff1[i] != ' ' && buff1[i] != '\0') {
            number++;
            i++;
        }
        if (number < min) {
            min = number;
            minS = start;
        }
    }
    cout << "Самая короткая группа: ";
    for (int k = 0; k < min; k++)
        cout << buff1[minS + k];
    cout << endl;
    return 0;
}
