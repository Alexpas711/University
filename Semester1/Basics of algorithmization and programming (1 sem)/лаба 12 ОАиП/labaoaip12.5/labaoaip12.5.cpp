#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int N = 100;
	int A[N], B[N], n, m = 0;
	cout << "Введите количество элементов последовательности: ";
	cin >> n;
	cout << "Введите элементы последовательности: ";
	for (int *i = A; i < A+n; i++)
	{
		cin >> *i;
	}
	for (int *i = A; i < A+n-1; i++)
	{
		if (*i + 1 != *(i+1))
		{
			for (int k = *i + 1; k < *(i+1); k++)
			{
				*(B+m) = k;
				m++;
			}
		}
	}
	int min = B[0];
	for (int *i =B + 1; i < B+m; m++)
	{
		if (*i < min)
			min = *i;
	}
	cout << "min=" << min;
}