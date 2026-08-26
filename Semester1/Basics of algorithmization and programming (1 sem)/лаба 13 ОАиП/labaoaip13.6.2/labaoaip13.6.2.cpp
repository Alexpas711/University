#include <stdio.h>
int main() {
    char s[256];
    int number1 = 0, number2 = 0, numbermax1 = 0, numbermax2 = 0, n = 0, max = 0, m=0;
    char* ps;
    puts("Input string: ");
    gets_s(s); 
    for (ps = s; *ps != 0; ps++, m++) {
        if (*ps != ' ') {
            if (n == 0) {
                number1++;
                number2 = m;
            }
            n++;
        }
        else {
            if (n > max) {
                max = n;
                numbermax1 = number1;
                numbermax2 = number2 + 1;
            }
            n = 0;                   
        }
    }
    if (n > max) {
        max = n;
        numbermax1 = number1;
        numbermax2 = number2;
    }
    printf("Max %d\n", max);
    printf("Number1  %d\n", numbermax1);
    printf("Number2  %d\n", numbermax2);
}