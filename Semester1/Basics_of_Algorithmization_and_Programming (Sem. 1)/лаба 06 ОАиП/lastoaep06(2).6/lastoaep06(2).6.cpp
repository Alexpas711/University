#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float P=0, Q=0, D=0;
	cout << "P=";
	cin >> P;
	cout << "Q=";
	cin >> Q;
	while (P < Q)
	{
		P = P * 1.03;
		D++;
	}
	cout << "D=" << D;
}
