#include <iostream>
#include <fstream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream f1("FILE1.txt");
    f1 << "Пасевич" << endl;
    f1 << "Алексей" << endl;
    f1 << "Викторович" << endl;
    f1.close();

    ifstream fin("FILE1.txt");
    ofstream fout("FILE2.txt");

    char buff[200];
    int number = 0;
    while (fin.getline(buff, 200)) {
        number++;
        if (number % 2 == 0) {
            fout << buff << endl;
        }
    }
    fin.close();
    fout.close();
    ifstream fsize1("FILE1.txt");
    int size1 = 0;

    while (fsize1.getline(buff, 200)) {
        for (int i = 0; buff[i] != '\0'; i++)
            size1++;  
    }
    fsize1.close();
    ifstream fsize2("FILE2.txt");
    int size2 = 0;
    while (fsize2.getline(buff, 200)) {
        for (int i = 0; buff[i] != '\0'; i++)
            size2++; 
       
    }
    fsize2.close();
    cout << "Размер FILE1: " << size1 << endl;
    cout << "Размер FILE2: " << size2 << endl;
}
