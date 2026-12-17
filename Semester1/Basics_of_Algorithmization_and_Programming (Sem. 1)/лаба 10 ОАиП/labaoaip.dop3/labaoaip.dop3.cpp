#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int k, sum = 1, max=0;
	const int N = 100;
	float A[N];
	cout << "Введите размер массива ";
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
				sum += 1;
			else sum = 1;
		if (sum > max)
			max = sum;
	}
	cout << "Количество идущих одинаковых элементов: " << max << endl;
}