#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int k, p=0;
	const int N = 100;
	float A[N];
	cout << "Введите размер массива";
	cin >> k;
	cout << "Введите элементы массива ";
	for (int i = 0; i < k; i++)
	{
		cin >> A[i];
		cout << " ";
	}
	for (int i = 0; i < k; i++)
	{
		if (A[i] == A[i + 1])
			p++;
	}
	cout << "Количество пар: " << p << endl;
}