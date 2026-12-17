#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float k=1, y[] = { 1.3,1,0.9,0.5,8 }, min;
	min = y[0];
	for (int i = 0; i < 5; i++)
	{
		if (y[i] < min)
		{
			min = y[i];
		}
	}
	for (int i = 0; i < 5; i++)
	{
		k *= (y[i] + min);
	}
	cout << "k=" << k <<endl;
	cout << "min=" << min << endl;
}