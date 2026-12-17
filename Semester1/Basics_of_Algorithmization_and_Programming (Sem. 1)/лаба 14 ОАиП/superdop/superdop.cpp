#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int n = 3;
	int B[n][n], C[n][n];
	cout << "Введите элементы массива" << endl;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			cin >> B[i][j];


	for (int i = 0; i < n; i++)
	{
		int dopik = B[i][i];
		B[i][i] = B[i][n - 1 - i];
		B[i][n - 1 - i] = dopik;
	}
	cout << endl;

	cout << "Исходный массив:" << endl;
	for (int i = 0; i < n; i++)
	{
		cout << "\n";
		for (int j = 0; j < n; j++)
			cout << B[i][j] << " ";
	}
}
