#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = -4.2, t[] = {5, 1, -3, 9, -1}, i = 4,d,f;
	for (int n = 0; n <= 4; n++) {
		d = i + 2 * t[n] * (1 + sqrt(3 * pow(a, 2)));
		if (d > t[n] * (t[n] + 1)) {
			f = t[n] * i;
		}
		else {
			f = exp((t[n]) - d) + 9;
		}
		cout << "t=" << t[n] << endl;
		cout << "d=" << d << endl;
		cout << "f=" << f << endl;
	}
}