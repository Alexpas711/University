#include <iostream>
using namespace std;
int main()
{
    double d = 0.5 * pow(10, -8), c = 9, a = 1.5, t = 0, y = 0;
    t = (d * c + a * sqrt(c - 1));
    y = 0.5 * t / d + exp(a);
    cout << t << endl;
    cout << y << endl;
}