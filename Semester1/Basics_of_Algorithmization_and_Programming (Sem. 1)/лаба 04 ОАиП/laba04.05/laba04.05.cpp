#include <iostream>
#include <iomanip>
void main()
{
	setlocale(LC_CTYPE, "Russian");
	using namespace std;
	char a, probel;
	probel = ' ';
	cout << "Введите символ:";
	cin >> a;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(10) << setfill(a) << a << endl;
}
