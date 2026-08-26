#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	int min, max,N=0, n = 0, x = 0, i1 = 0, i2 = 0;
	cout << "n=";
	cin >> n;
	cout << "x=";
	cin >> x;
	min = max = x;
	for (int i = 1; i < n; i++)
	{
		cout << "x=";
		cin >> x;
		if (x < min)
		{
			min = x;
			i1 = i;
		}
		if (x > max)
		{
			max = x;
			i2 = i;
		}
	}
	if (i1 > i2) N = i1 - i2 - 1;
	if (i2 > i1) N = i2 - i1 - 1;
	if (i2 == i1) N = 0;
	cout << "N=" << N << endl;
}