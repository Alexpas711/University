#include <iostream>
#include <fstream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream f1("FILE1.txt");
    f1 << "Алексей 214" << endl;
    f1 << "Пасевич Алексей" << endl;
    f1 << "2007" << endl;
    f1.close();
    ifstream fin("FILE1.txt");
    ofstream fout("FILE2.txt");
    char buff[200];
    int A = 0;
    while (fin.getline(buff, 200)) {
        bool tf = false;
        for (int i = 0; buff[i] != '\0'; i++) {
            if (buff[i] >= '0' && buff[i] <= '9') {
                tf = true;
                break;
            }
        }
        if (!tf) {
            fout << buff << endl;
            if (buff[0] == 'А') {
                A++;
            }
        }
    }
    fin.close();
    fout.close();
    cout << "Количество 'А': " << A << endl;
    return 0;
}
