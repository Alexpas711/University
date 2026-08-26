#include <iostream>
#include <ctime>
using namespace std;
void main()
{
	const int N = 100;
	int n, *pk, A[N], max = 0;
	srand(time(0));
	cout << "n= ";
	cin >> n;
	for (pk = A; pk < A + n; pk++)
	{ 
		*pk = rand() % 99;
		cout << *pk << " ";
	}
	cout << endl;
	for (pk = A; pk < A + n; pk++)
	{
		if (*pk > max)
			max = *pk;
	}
	cout << "max=" << max;
}