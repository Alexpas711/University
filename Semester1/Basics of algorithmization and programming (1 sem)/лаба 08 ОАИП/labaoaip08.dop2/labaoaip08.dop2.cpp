#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	int N=0, n = 0, x = 0;
	cout << "n=";
	cin >> n;
	for (int i = 1; i < n+1; i++)
	{
		cout << "x=";
		cin >> x;
		if (x < 0)
		{
			N = i;
		}
	}
	cout << "N=" << N << endl;
}