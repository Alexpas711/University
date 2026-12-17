#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	const int N=7;
	int k;
	float n[N], max=0,sum=0;
	cout << "Введите количество недель: ";
	cin >> k;
	for (int i = 0; i < k; i++)
	{
		sum = 0;
		for (int l = 0; l < 7; l++)
		{
			cout << "Введите количество осадков ежедневно: ";
			cin >> n[l];
			sum += n[l];
		}
		cout << endl;
		if (sum > max)
			max = sum;
	}
	cout << "max " << max;
}