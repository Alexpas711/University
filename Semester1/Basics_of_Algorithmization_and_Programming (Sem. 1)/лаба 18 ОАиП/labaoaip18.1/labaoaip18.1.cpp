#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int a;
	cout << "Введите число в десятичной системе счисления: " << endl;
	cin >> a;


	cout << "С помощью функции: " << endl;
	char tmp[33];
	_itoa_s(a, tmp, 2);
	cout << "В двоичном виде: " << tmp << endl;
	_itoa_s(a, tmp, 8);
	cout << "В восьмеричном виде: " << tmp << endl;
	_itoa_s(a, tmp, 16);
	cout << "В шестнадцатеричном виде: " << tmp << endl;
	cout << endl;


	cout << "С помощью манипуляторов: " << endl;
	cout << "В десятичном виде: " << dec << a << endl;
	cout << "В восьмеричном виде: " << oct << a << endl;
	cout << "В шестнадцатеричном виде: " << hex << a << endl;
	cout << endl;


	cout << "С помощью спецификаторов: " << endl;
	printf("В десятичном виде: %d\n", a);
	printf("В восьмеричном виде: %o\n", a);
	printf("В шестнадцатеричном виде: %x\n", a);
	cout << endl;


	cout << "С помощью цикла: " << endl;
	cout << "В двоичном виде: ";
	int C[50], D[50];
	int f = 0;
	int original = a;
	while (a > 0)
	{
		C[f] = a % 2;
		a /= 2;
		f++;
	}
	for (int g = 0; g < f; g++)
		D[g] = C[f - 1 - g];
	D[f] = '\0';
	for (int g = 0; g < f; g++)
		cout << D[g];
	cout << endl;


	cout << "В восьмеричном виде: ";
	int A[50], B[50];
	int i = 0;
	a = original;
	while (a > 0)
	{
		A[i] = a % 8;
		a /= 8;
		i++;
	}
	for (int j = 0; j < i; j++)
		B[j] = A[i - 1 - j];
	B[i] = '\0';
	for (int j = 0; j < i; j++)
		cout << B[j];
	cout << endl;



	cout << "В шестнадцатеричном виде: " ;
	int E[50], F[50];
	a = original;
	int sum = 0;
	char abcdef[] = "0123456789abcdef";
	for (int t = 0; a > 0; t++)
	{
		int r = 0;
		r = a % 16;
		E[t] = abcdef[r];
		a /= 16;
		sum = t + 1;
	}
	for (int j = 0; j < sum; j++)
		F[j] = E[sum - 1 - j];
	F[i] = '\0';
	for (int j = 0; j < sum; j++)
		cout << (char)F[j];
	cout << endl;
}


