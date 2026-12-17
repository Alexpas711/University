#include <iostream>
#include <fstream>
using namespace std;

int main() {
    setlocale(LC_CTYPE, "Rus");
    ifstream f("data.bin", ios::binary);
    if (!f) { cout << "Нет файла data.bin" << endl; return 1; }

    ofstream a("data.asm");
    a << ".686\n.model flat, stdcall\n.stack 4096\n\n";
    a << "includelib kernel32.lib\nExitProcess PROTO, dwExitCode:DWORD\n\n.data\n";

    char type;
    int value, ni = 0, nu = 0;
    while (f.read(&type, 1) && f.read((char*)&value, 4)) {
        if (type == 0x01) {                                  
            ni++;
            a << "int" << ni << "_type  BYTE   01h\n";
            a << "int" << ni << "_val   SDWORD " << value << "\n";
            cout << "int " << ni << " = " << value << endl;
        }
        else {                                            
            nu++;
            a << "uint" << nu << "_type BYTE   02h\n";
            a << "uint" << nu << "_val  DWORD  " << (unsigned int)value << "\n";
            cout << "unsigned " << nu << " = " << (unsigned int)value << endl;
        }
    }

    a << "\n.code\nmain PROC\n";
    for (int k = 1; k <= ni; k++) a << "    mov eax, int" << k << "_val\n";
    for (int k = 1; k <= nu; k++) a << "    mov ebx, uint" << k << "_val\n";
    a << "    invoke ExitProcess, 0\nmain ENDP\nEND main\n";

    cout << "Создан data.asm" << endl;
    return 0;
}