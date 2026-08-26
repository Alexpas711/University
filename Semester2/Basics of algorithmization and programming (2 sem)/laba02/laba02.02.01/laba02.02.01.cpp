#include <iostream>
#include <fstream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    ofstream fout1("FILE1.txt");
    fout1 << "Алексей" << endl;
    fout1 << "Пасевич" << endl;
    fout1 << "Виктровович" << endl;
    fout1 << "Алексей Викторович" << endl;
    fout1.close();

    ifstream fin("FILE1.txt");
    ofstream fout("FILE2.txt");

    char buff[200];
    int number = 0;

    while (fin.getline(buff, 200)) {
        if (buff[0] == 'А') {
            fout << buff << endl;
            int i = 0;
            while (buff[i] != '\0') {
                while (buff[i] == ' ')
                    i++;
                if (buff[i] == '\0')
                    break;
                number++;
                while (buff[i] != ' ' && buff[i] != '\0')
                    i++;
            }
        }
    }
    fin.close();
    fout.close();

    cout << "Количество слов в FILE2: " << number << endl;
}
