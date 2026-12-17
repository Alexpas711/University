#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float n = 0, p = 0, c = 0, s = 0;
	cout << "n=";
	cin >> n;
	cout << "p=";
	cin >> p;
	for (int i = 1; i <= n; i++)
	{
		cin >> s;
		c = c + s / 100 * (100 - p);
	}
	cout << c;
}