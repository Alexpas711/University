#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = 3, x = 3, b = 6, s1 = 0, s2 = 0, n = 200, h, s = 0;
	h = (b - a) / (2 * n);
	x = a + 2 * h;

	for (int i = 0; i < n; i++)
	{
		s2 = s2 + (pow(x, 3) + 3);
		x = x + h;
		s1 = s1 + (pow(x, 3) + 3);
		x = x + h;
		s = (h / 3) * ((pow(a, 3) + 3) + 4 * (pow(x, 3) + 3 + h) + 4 * s1 + 2 * s2 + (pow(b, 3) + 3));
	}
	cout << "s=" << s;
}