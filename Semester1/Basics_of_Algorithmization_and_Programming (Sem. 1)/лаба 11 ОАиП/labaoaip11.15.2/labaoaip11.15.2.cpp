#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int A, B, n, p, m, q, maskA, maskB;
	char tmp[33];
	cout << "A=";
	cin >> A;
	_itoa_s(A, tmp, 2);
	cout << "A=" << tmp << endl;
	cout << "n=";
	cin >> n;
	cout << "p=";
	cin >> p;
	maskA = ((1 << n) - 1) << p;
	_itoa_s(maskA, tmp, 2);
	cout << "maskA=" << tmp << endl;
	_itoa_s((A & ~maskA), tmp, 2);
	cout << "A=" << tmp << endl;
}