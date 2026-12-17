#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int f, b = 0, a, i=0;
	cout << "f=";
	cin >> f;
	for (int a = 1; a < 10; ++a) {
		b = f - a;
		if (0<b && b<10) {
			i += 1;
		    cout << "Результат:" << a * 10 + b << endl;
	        }
	}
	cout << "Количество:" << i << endl;
}