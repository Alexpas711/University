#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float c1, c2;
	cout << "C1=";
	cin >> c1;
	cout << "C2=";
	cin >> c2;
	for (int i = 0; i < 6; ++i)
	{
		c1 = c1 / 2;
		c2 = c2 + c1;
		c2 = c2 / 2;
		c1 = c1 + c2;
	}
	cout << "C1=" << c1 << endl;
	cout << "C2=" << c2 << endl;
}