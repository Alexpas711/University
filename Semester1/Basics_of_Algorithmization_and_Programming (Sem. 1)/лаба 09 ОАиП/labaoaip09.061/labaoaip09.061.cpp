#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float  a = 1.07, b=2.07, x=0, e=0.0001;
	while(abs(a-b)>2*e)
	{
		x = (a + b) / 2;
		if (((pow(x, 3) + 2 * x - 7) * (pow(a, 3) + 2 * x - 7)) <= 0) b = x;
		else a = x;
	}
	cout << "x=" << x;
}