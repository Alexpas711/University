#include <iostream>
#include <iomanip> 
void main()
{
	setlocale(LC_CTYPE, "Russian");
	using namespace std;
	char c, probel; probel = ' ';
	int a, b;
	cout << "Введите символ "; cin >> c;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(c) << c << endl;
	cout << setw(34) << setfill(probel) << probel;
	cout << setw(12) << setfill(c) << c << endl;
	cout << setw(33) << setfill(probel) << probel;
	cout << setw(14) << setfill(c) << c << endl;
	cout << "Введите число в 10с/c для представления его в 8с/c= " << endl;
	cin >> dec >> a;
	cout << oct << a << endl;
	cout << "Введите число в 10с/c для представляния его в 16с/c= " << endl;
	cin >> dec >> b;
	cout << hex << b << endl;
}