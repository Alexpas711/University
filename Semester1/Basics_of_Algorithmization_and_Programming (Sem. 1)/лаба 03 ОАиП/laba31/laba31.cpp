#include <iostream>
using namespace std;
int main()
{
    double y = 0.5, c = 1.4, x = 2 * pow(10, -4), z = 0, u = 0;
    z = exp(c * x) / y + 3;
    u = sqrt(z * z * z - 0.1 * z);
    cout << z << endl;
    cout << u << endl;
}