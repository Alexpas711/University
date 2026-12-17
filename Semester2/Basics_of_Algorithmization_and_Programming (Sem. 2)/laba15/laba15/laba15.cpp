#include <iostream>
using namespace std;
void bubbleSort(int a[], int n)
{
	int i, j, t;
	for (i = 1; i < n; i++)
		for (j = n - 1; j >= i; j--)
			if (a[j - 1] > a[j])
			{
				t = a[j - 1];
				a[j - 1] = a[j];
				a[j] = t;
			}
}
void main()
{
	setlocale(LC_ALL, "Rus");
	int size, i, A[100];
	cout << "Количество элементов = ";
	cin >> size;
	for (i = 0; i < size; i++)
	{
		cout << i + 1 << " элемент = ";
		cin >> A[i];
	}
	bubbleSort(A, size);
	cout << "Результирующий массив: ";
	for (i = 0; i < size; i++)
		cout << A[i] << " ";
	cout << endl;
}

