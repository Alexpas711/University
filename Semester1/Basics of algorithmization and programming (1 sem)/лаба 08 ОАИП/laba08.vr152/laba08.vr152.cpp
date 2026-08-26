#include <iostream>
using namespace std;
int main()
{
    double x[] = { 5, 4, 3, 2, 6, 1 };
    double a = 0, max = 0;
    double c = 0;
    for (int i = 0; i < 5; i++)
    {
        if (x[i] > max) max = x[i];
    }
    a = max;
    c = (a / (1 + x[0])) + (a / (1 + x[1])) + (a / (1 + x[2])) + (a / (1 + x[3])) + (a / (1 + x[4])) + (a / (1 + x[5]));
    cout << c << endl;
    cout << a << endl;
}