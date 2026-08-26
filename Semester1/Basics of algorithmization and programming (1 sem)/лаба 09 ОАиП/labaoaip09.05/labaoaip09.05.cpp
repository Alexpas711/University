#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = 1, x = 1, b = 3, n = 200, h, s=0;
	h = (b - a) / n;
	for (int i=0; i < n; i++) 
	{
		s = s + h * ((sin(x) + 1 + sin(x + h) +1 ) / 2);
		x = x + h;
	}
	cout << "s=" << s;
}