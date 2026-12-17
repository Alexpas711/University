#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = 3, x = 3, b = 6, n = 200, h, s = 0;
	h = (b - a) / n;
	for (int i = 0; i < n; i++)
	{
		s = s + h * ((pow(x, 3) + 3 + pow(x + h, 3) + 3) / 2);
		x = x + h;
	}
	cout << "s=" << s;
}