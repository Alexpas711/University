#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int n = 3, m = 3;
	int B[n][m], column, sum = 0;
	float sr;
	cout << "Введите элементы массива" << endl;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			cin >> *(*(B+i)+j);
	for (int j = 0; j < m; j++)
	{ 
		int k = 0;
		for (int i = 0; i < n; i++)
		{
			if (*(*(B + i) + j) < 0)
				k++;
		}
			if (k == n)
			{
				column = j;
				break;
			}
	}
	for (int i = 0; i < n; i++)
		sum += *(*(B + i) + column);
	sr = (float) sum / n;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			*(*(B + i) + j) -= sr;
	for (int i = 0; i < n; i++)
	{ 
		for (int j = 0; j < m; j++)
			cout << *(*(B + i) + j) << "\t";
		cout << endl;
	}
}