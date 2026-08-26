#include <iostream>
using namespace std;

void main()
{
	setlocale(LC_CTYPE, "Russian");
	int i, k, size = 4, n=0;
	float sr, sum=0, massivA[] = { 5, -4, 17.1, 9, 1 };
	cout << "Введите номер элемента (от 0 до 4)";
	cin >> k;
	for (i = k; i <= size; i++)
		massivA[i] = massivA[i + 1];
	size--;
	for (i = 0; i <= size; i++)
	{
		cout << massivA[i] << endl;
		sum += massivA[i];
		n++;
	}
	sr = sum / n;
	cout << "Среднее значение элементов массива " << sr << endl;
}

