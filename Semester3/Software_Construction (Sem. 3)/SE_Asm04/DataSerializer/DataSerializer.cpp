#include <iostream>
#include <fstream>
using namespace std;

void writeCell(ofstream& f, char type, int value) {
    f.write(&type, 1);
    f.write((char*)&value, 4);
}

int main() {
    setlocale(LC_CTYPE, "Rus");
    int i[4] = { 1, -20025, 2147483647, -2147483647 - 1 };      
    unsigned int u[3] = { 0, 22320235, 4294967295u };             

    ofstream f("data.bin", ios::binary);
    for (int k = 0; k < 4; k++) writeCell(f, 0x01, i[k]);
    for (int k = 0; k < 3; k++) writeCell(f, 0x02, (int)u[k]);

    cout << "Записано в data.bin" << endl;
    return 0;
}