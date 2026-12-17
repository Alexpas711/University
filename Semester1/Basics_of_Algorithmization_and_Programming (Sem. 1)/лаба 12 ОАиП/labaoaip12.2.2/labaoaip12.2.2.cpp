#include <iostream>
using namespace std;
void main()
{
	const int N = 1000;
	int n, A[N], max=0;
	cout << "n= ";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		A[i] = rand() % 99;
		cout << A[i] << " ";
	}
	for (int i = 0; i < n; i++)
	{
		if (A[i] > max)
			max = A[i];
	}
	cout << "max=" << max;
}
		


