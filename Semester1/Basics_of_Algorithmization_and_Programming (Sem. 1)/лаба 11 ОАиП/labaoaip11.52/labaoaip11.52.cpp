#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");

	int A, B, n, p, m, q, maskA, maskB;
	char tmp[33];

	cout << "A = ";
	cin >> A;
	_itoa_s(A, tmp, 2);
	cout << "A = " << tmp << endl;
	cout << "n = ";
	cin >> n;
	cout << "p=";
	cin >> p;
	maskA = ((1<<n)-1) << p;
	_itoa_s(maskA, tmp, 2);
	cout << "maskA=" << tmp << endl;
	_itoa_s((A & ~maskA), tmp, 2);
	cout << "A=" << tmp << endl;
	cout << "B=";
	cin >> B;
	_itoa_s(B, tmp, 2);
	cout << "B=" << tmp << endl;
	cout << "m=";
	cin >> m;
	cout << "q=";
	cin >> q;
	maskB = ((1 << n) - 1) << p;
	_itoa_s(maskB, tmp, 2);
	cout << "maskB=" << tmp << endl;
	_itoa_s((B & ~maskB), tmp, 2);
	cout << "B=" << tmp << endl;
	_itoa_s((A&~maskA)|(B&~maskB), tmp, 2);
	cout << "A и B=" << tmp;
}

