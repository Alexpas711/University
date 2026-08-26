#include <iostream>

void main() {
    char oct[] = "724";
    char hex[30];
    std::cout << "Oct: " << oct << std::endl;
    int dec = 0, base = 1, len = strlen(oct);
    for (int i = len - 1; i >= 0; i--) {
        dec += (oct[i] - '0') * base;
        base *= 8;
    }
    std::cout << "Dec: " << dec << std::endl;
    _itoa_s(dec, hex, 16);
    std::cout << "Hex: " << hex << std::endl;
}