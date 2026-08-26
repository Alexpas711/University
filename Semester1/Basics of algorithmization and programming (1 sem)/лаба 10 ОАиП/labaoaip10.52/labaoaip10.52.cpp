#include <iostream>
#include <ctime>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int N = 100;
	int b, i, k, A[N], rmn = 0, rmx = 99;
	cout << "Введите размер массива ";
	cin >> k;
	cout << "Массив А:" << endl;
	srand((unsigned)time(NULL));
	for (i = 0; i < k; i++)
	{
		A[i] = (int)(((double)rand() / (double)RAND_MAX) * (rmx - rmn) + rmn);
		cout << A[i] << " ";
	}
	cout << endl;
	for (int n = 0; n < k; n++)
	{
		for (int m = n+1; m < k; m++)
		{
			if (A[n] == A[m]) {
				for (b = m; b < k - 1; b++)
					A[b] = A[b + 1];
				k--;
				m--;
			}
		}
	}
	for (i = 0; i < k; i++)
		cout << A[i] << " ";
}
