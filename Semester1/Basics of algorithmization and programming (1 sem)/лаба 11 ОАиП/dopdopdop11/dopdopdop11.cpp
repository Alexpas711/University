#include <iostream>
using namespace std;
int main()
{
int a = 7, b = 9, s = 0;
char tmp[17];
_itoa_s(a & b, tmp, 2);
cout << tmp << endl;
s = a * b;
_itoa_s(s, tmp, 2);
cout << tmp << endl;
}