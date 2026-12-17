#include <iostream>
using namespace std;
int main()
{
	int a = 0, b = 0, c = 0, x = 0, y = 0;
	cin >> x;
	a = x / 100;
	b = x / 10;
	c = b % 10;
	y = c * 100 + b * 10 + a;
	cout << y;
}
