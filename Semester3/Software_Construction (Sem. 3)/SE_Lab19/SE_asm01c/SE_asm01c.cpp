#include <iostream>
#pragma comment(lib, "..\\Debug\\SE_asm01a.lib")

extern "C"
{
    int __stdcall getmin(int* arr, int n);
    int __stdcall getmax(int* arr, int n);
}

int main()
{
    int massiv[10] = { 5, -3, 12, 7, 0, 9, -8, 4, 15, 1 };
    int sum = getmax(massiv, 10) + getmin(massiv, 10);
    std::cout << "getmax + getmin = " << sum << std::endl;
    return 0;
}