#include <iostream>
using namespace std;
int main()
{
    double x[] = { 1.1, 6.2, 3, -4, 6, 1 };
    double t = 0.45, q = 0;
    q = t + ((x[0] + 1) / x[0]) + ((x[1] + 1) / x[1]) + ((x[2] + 1) / x[2]) + ((x[3] + 1) / x[3]) + ((x[4] + 1) / x[4]) + ((x[5] + 1) / x[5]);
    cout << q;
}