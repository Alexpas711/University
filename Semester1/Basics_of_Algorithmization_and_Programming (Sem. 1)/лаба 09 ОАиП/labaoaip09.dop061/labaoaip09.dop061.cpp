#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float  a = 0.67, b = 1.67, x = 0, e = 0.0001;
	while (abs(a - b) > 2 * e)
	{
		x = (a + b) / 2;
		if (((pow(x, 3) + 2 * x - 4) * (pow(a, 3) + 2 * x - 4)) <= 0) b = x;
		else a = x;
	}
	cout << "x=" << x;
}