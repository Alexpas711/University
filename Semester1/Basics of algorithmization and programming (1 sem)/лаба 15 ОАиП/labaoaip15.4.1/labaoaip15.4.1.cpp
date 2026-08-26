#include <iostream>
#include <stdlib.h>
using namespace std;
void main()
{
	setlocale(LC_CTYPE, "Russian");
	int* A, i, n, k = 1;
	cout << "Введите размер массива, k<30: ";
	cin >> n;
	if (!(A = (int*)malloc(n * sizeof(int))))   
	{	                                      
		cout << "Не хватает памяти";
		return;
	}
	for (i = 0; i < n; i++)
	{
		cout << "Введите элемент " << i + 1 << endl;
		cin >> *(A + i);
	}
	for (i = 0; i < n; i++)
		cout << *(A + i) << " ";
	cout << endl;
	for (i = 0; i < n; i++)
	{
		if (*(A + i) == 0)
			break;
		k++;
	}
	cout << "k = " << k;
	free(A);
}