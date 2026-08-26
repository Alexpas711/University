#include <iostream>
using namespace std;

int OctToDec(const char oct[]) {
    int dec = 0, base = 1, len = strlen(oct);
    for (int i = len - 1; i >= 0; i--) {
        dec += (oct[i] - '0') * base;
        base *= 8;
    }
    return dec;
}

void DecToHex(int dec, char hex[]) {
    const char digits[] = "0123456789ABCDEF";
    int i = 0;
    while (dec > 0) {
        hex[i++] = digits[dec % 16];
        dec /= 16;
    }
    hex[i] = '\0';
    for (int j = 0; j < i / 2; j++) {
        char tmp = hex[j];
        hex[j] = hex[i - j - 1];
        hex[i - j - 1] = tmp;
    }
}

void main() {
    char oct[] = "276";
    char hex[30];
    int dec = OctToDec(oct);
    DecToHex(dec, hex);
    cout << "Oct: " << oct << endl;
    cout << "Dec: " << dec << endl;
    cout << "Hex: " << hex << endl;
}