#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = 1, x = 0, b = 3,s1=0,s2=0, n = 200, h, s = 0;
	h = (b - a) /(2* n);
	x = a + 2 * h;

	for (int i = 0; i < n; i++)
	{
		s2 = s2 + (sin(x) + 1);
		x = x + h;
		s1 = s1 + (sin(x) + 1);
		x = x + h;
		s=(h/3)*((sin(a)+1)+4*(sin(a)+1+h)+4*s1+2*s2+(sin(b)+1));
	}
	cout << "s=" << s;
}