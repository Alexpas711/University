#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a = -1.4, m = 16, w, r;
	float j[] = { 1.7, 9.1, 5 };
	for (int i = 1; i <= 3; i++)
	{
		w = tan(a / 3) + exp(a / m);
		r = 0.9 * sqrt(w + j[i]) + abs(pow(a, 2) - 1);
		cout << "r=" << r << endl;
	}
}