#include <iostream>
using namespace std;
void main()
{
	setlocale(LC_CTYPE, "Russian");
	int n = 4, ** A,count=0;
	A = new int* [n];
	for (int i = 0; i < n; i++)
		A[i] = new int[n];
	cout << "Введите элементы";
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			cin >> *(*(A+i)+j);
	for (int k = 0; k < n; k++) {
		for (int j = 0; j < n; j++)
			cout << "\t" << *(*(A + k) + j);
		cout << endl;
	}
	for (int k = 0; k < n; k++)
	{
		int count = 0;
		for (int j = 0; j < n; j++)
		{
			if (*(*(A + k) + j) == *(*(A + j) + k))
				count++;
		}
		if (count == n)
			cout << "k = " << k+1 << endl;
	}
	for (int i = 0; i < n; i++)
		delete[] A[i];
	delete[] A;
}