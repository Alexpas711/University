#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float n = 0, f1=0, f2=0, c=0;
	cout << "n=";
	cin >> n;
	cin >> f1;
	
	for (int i = 2; i <= n; i++)
	{
		cin >> f2;
		if (f1 > 0 && f2 < 0)
		c++;
		if (f1 < 0 && f2 > 0)
		c++;
		f1 = f2;
	}
	cout << "c=" << c;
}