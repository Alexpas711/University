#include <iostream>
#include <fstream>
using namespace std;
void write(char mas1[], char mas2[]) {
    ofstream fout("FILE1.txt");
    fout << mas1 << endl;
    fout << mas2 << endl;
    fout.close();
}
void read(char buff1[], char buff2[]) {
    ifstream fin("FILE1.txt");
    fin.getline(buff1, 100);
    fin.getline(buff2, 100);
    fin.close();
}
void writelast(char buff1[], char buff2[], int letter11, int min, int letter22, int max) {
    ofstream fout1("FILE2.txt");
    for (int i = 0; i < min; i++) {
        fout1 << buff1[letter11 + i];
    }
    fout1 << endl;
    for (int i = 0; i < max; i++) {
        fout1 << buff2[letter22 + i];
    }
    fout1 << endl;

    fout1.close();
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    char mas1[100], mas2[100];
    char buff1[100], buff2[100];
    int min = 100, max = 0;
    int letter11 = 0, letter22 = 0;
    cin.getline(mas1, 100);
    cin.getline(mas2, 100);
    write(mas1, mas2);
    read(buff1, buff2);
    for (int i = 0; buff1[i] != '\0'; i++) {
        while (buff1[i] == ' ')
            i++;
        int letter1 = i;
        int number1 = 0;

        while (buff1[i] != ' ' && buff1[i] != '\0') {
            number1++;
            i++;
        }

        if (number1 > 0 && number1 < min) {
            min = number1;
            letter11 = letter1;
        }
    }
    for (int i = 0; buff2[i] != '\0'; i++) {
        while (buff2[i] == ' ')
            i++;
        int letter2 = i;
        int number2 = 0;
        while (buff2[i] != ' ' && buff2[i] != '\0') {
            number2++;
            i++;
        }
        if (number2 > max) {
            max = number2;
            letter22 = letter2;
        }
    }
    writelast(buff1, buff2, letter11, min, letter22, max);
    cout << "Результат записан в FILE2.txt" << endl;
    return 0;
}
