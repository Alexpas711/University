#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int n = 3;
	int B[n][n];
	cout << "Введите элементы массива" << endl;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			cin >> B[i][j];

	cout << "Исходный массив:" << endl;
	for (int i = 0; i < n; i++)
	{
		cout << "\n";
		for (int j = 0; j < n; j++)
			cout << B[i][j] << " ";
	}
	int min = B[0][0];
	for (int i = 0; i < n; i++) {
		if (min > B[i][i])
			min = B[i][i];
	}
	cout << "min = " << min;
}