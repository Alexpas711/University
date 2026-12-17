#include <iostream>
void main()
{
	setlocale(LC_CTYPE, "Russian");
	using namespace std;
	int t;
	char a;
	float b;
	double c;
	cout << "Введите t=";
	cin >> t;
	cout << "Введите a=";
	cin >> a;
	cout << "Введите b=";
	cin >> b;
	cout << "Введите c=";
	cin >> c;
	cout << "t=" << t << endl;
	cout << "a=" << a << endl;
	cout << "b=" << b << endl;
	cout << "c=" << c << endl;
	cout << "Тип Размер в байтах" << endl;
	cout << "int: " << sizeof(int) << endl;
	cout << "char: " << sizeof(char) << endl;
	cout << "float: " << sizeof(float) << endl;
	cout << "double: " << sizeof(double) << endl;
	// sizeof определяет размер объекта в байтах
}

