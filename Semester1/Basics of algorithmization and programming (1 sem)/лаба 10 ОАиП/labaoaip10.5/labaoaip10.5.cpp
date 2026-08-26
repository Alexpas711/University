#include <iostream>
#include <ctime>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int N = 100;
	int h=0, i, sz, A[N], rmn = 0, rmx = 99;
	cout << "Введите размер массива ";
	cin >> sz;
	cout << "Массив А:" << endl;
	srand((unsigned)time(NULL));
	for (i = 0; i < sz; i++)
	{
		A[i] = (int)(((double)rand() / (double)RAND_MAX) * (rmx - rmn) + rmn);
	}
	for (i = 0; i < sz; i++) cout << A[i] << " ";
	cout << endl;
	A[sz] = 0;
	A[sz + 1] = 0;
	A[sz + 2] = 0;
	sz += 3;
	for (i = 0; i < sz && h < 5; i++)
	{
		if (A[i] % 2 != 0)
		{
			for (int b = i; b < sz - 1; b++)
				A[b] = A[b + 1];
			sz--;
			h++;
			i--;
		}
	}
	for (i = 0; i < sz; i++) cout << A[i] << " ";
}
