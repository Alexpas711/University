#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	double r, p, q, S, a, rr;
	cout << "Введите r=";
	cin >> r;
	cout << "Введите p=";
	cin >> p;
	cout << "Введите q=";
	cin >> q;
	S = (p * q) / 2;
	cout << "S=" << S << endl;
	a = sqrt(pow(p / 2, 2) + pow(q / 2, 2));
	cout << "a=" << a << endl;
	rr = S / (2 * a);
	cout << "rr=" << rr << endl;
	if (rr < r)
		cout << "Шар не пройдет" << endl;
	else
		cout << "Шар пройдет" << endl;
	return 0;
}
   



