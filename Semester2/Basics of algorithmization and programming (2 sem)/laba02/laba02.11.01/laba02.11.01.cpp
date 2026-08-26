#include <fstream>
#include <iostream>
using namespace std;
void main()
{
    setlocale(LC_ALL, "rus");
    char buff[100];            
    char bufff[100];
    ifstream fin("FILE1.txt");  
    ofstream fout("FILE2.txt");
    if (!fin.is_open())
        cout << "Файл не может быть открыт!\n";
    else
    {
        while (fin.getline(buff, 100)) {
            bool proverka = false;
            for (int i = 0; buff[i] != '\0'; i++) {
                if (buff[i] == ' ') {
                    proverka = true;
                    break;
                }
            }
            if (!proverka)
                fout << buff << endl;
        }
        fin.close();
        fout.close();
    }
}