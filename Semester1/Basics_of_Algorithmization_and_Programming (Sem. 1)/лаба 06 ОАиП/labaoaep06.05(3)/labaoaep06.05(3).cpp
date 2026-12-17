#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float m = 16, j=0, w=0, r=0;
	float a[]={0.2, -4, 0.6};
	for (int i = 0; i <= 2; i++)
	{
		j = 0.1;
		while (j <= 0.4)
		{
			w = tan(a[i] / 3) + exp(a[i] / m);
			r = 0.9 * sqrt(w + j) + abs(pow(a[i], 2) - 1);
			cout << "j=" << j << endl;
			cout << "r=" << r << endl;
			j = j + 0.1;
		}
	}
}