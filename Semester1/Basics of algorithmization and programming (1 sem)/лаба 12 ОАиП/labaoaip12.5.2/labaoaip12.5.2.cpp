#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int N = 100;
	float A[N], B[N];
	int x = 0, y = 0, z = 0, n, m;
	cout << "Введите количество элементов первого массива: ";
	cin >> n;
	cout << "Введите элементы первого массива: ";
	for (float *i = A; i < A+n; i++)
	{
		cin >> *i;
	}
	cout << "Введите количество элементов второго массива: ";
	cin >> m;
	cout << "Введите элементы второго массива: ";
	for (float *k = B; k < B+m; k++)
	{
		cin >> *k;
	}
	cout << "Введите z: ";
	cin >> z;
	for (float *i = A; i <A+n; i++)
	{
		if (*i < z)
			x++;
	}
	for (float *k = B; k <B+m; k++)
	{
		if (*k < z)
			y++;
	}
	cout << "Количество элементов, меньших значения z: " << x + y << endl;
	if (x < y)
	{
		for (float *i = A; i < A+n; i++)
		{
			cout << *i << " ";
		}
	}
	else 
		for (float *k = B; k <B+m; k++)
		{
			cout << *k << " ";
		}
}
