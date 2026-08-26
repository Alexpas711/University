#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	int n=0, x=0, sum=0;
	cout << "n=";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "x=";
		cin >> x;
		if (x % 2 == 0)
		{
			sum += x;
		}
	}
	cout << "sum=" << sum;
}