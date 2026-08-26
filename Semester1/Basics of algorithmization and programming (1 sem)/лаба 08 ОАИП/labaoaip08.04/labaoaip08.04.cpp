#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	float s, q=1, a = 5.45, y[] = { 2.1,7.7,-4,5,9 };
	int n=5;
	for (int i=0; i < n; i++)
	{
		cout << "y" << i << "=" << y[i] << endl;
		q *= y[i] * (pow(i, 2) + 1);
		cout << "q" << i << "=" << q << endl;
	}
	q = 4 * q;
	cout << "q=" << q;
	s = 2 * a + q * sin(a);
	cout << "s= " << s;
}
