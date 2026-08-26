#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float k = 0, n = 0.5;
	cout << "k=";
	cin >> k;
	for (int i = 1; i <= k; i++)
	{
		n = n * 2;
	}
	cout << n;
}