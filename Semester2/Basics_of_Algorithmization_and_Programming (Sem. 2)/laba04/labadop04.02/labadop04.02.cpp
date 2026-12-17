#include <stdio.h>

#define MAX 256
#define Okey       "Ok"
#define NOkey   "Not Ok"

int main()
{
    char s[MAX];
    int count;
    char* ps;

    puts("Enter string: ");
    gets_s(s, sizeof(s));

    for (count = 0, ps = s; *ps != '\0'; ps++)
    {
        if (*ps == '(') count++;
        if (*ps == ')') count--;

        if (count < 0) {
            puts(NOkey);
            return 0;
        }
    }

    if (count == 0)
        puts(Okey);
    else
        puts(NOkey);

    return 0;
}