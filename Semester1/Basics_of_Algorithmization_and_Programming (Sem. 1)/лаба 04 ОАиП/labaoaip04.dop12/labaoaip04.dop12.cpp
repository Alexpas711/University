#include <iostream>
#include <stdio.h>
#include <conio.h>
using namespace std;
void main()
{
    char symbol = 0;
    scanf_s(" %c", &symbol, 1);
    printf("\n\t %c \n\t %c \n\t %c \n\t %c", symbol, symbol, symbol, symbol);
    printf("\n %c %c %c %c %c %c %c %c %c ", symbol, symbol, symbol, symbol, symbol, symbol, symbol, symbol, symbol);
    printf("\n\t %c \n\t %c \n\t %c \n\t %c", symbol, symbol, symbol, symbol);
}
