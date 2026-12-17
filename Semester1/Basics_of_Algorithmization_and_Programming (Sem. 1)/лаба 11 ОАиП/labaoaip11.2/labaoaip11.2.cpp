#include <iostream> 
using namespace std;
void main()
{
	setlocale(LC_CTYPE, "Russian");
	int A = 100; char tmp[33];
	_itoa_s(A, tmp, 2);
	cout << " Число А: " << tmp << endl;
	_itoa_s(170, tmp, 2);
	cout << " Маска для А: " << tmp << endl;
	_itoa_s(A | 170, tmp, 2);
	cout << " Результат: " << tmp << endl;

}
