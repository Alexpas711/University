#include <iostream>
using namespace std;
void main()
{
	setlocale(LC_CTYPE, "Russian");
	float a=0, sum = 1;
	int i;
	const int size = 5;
	for (i = 0; i < size; i++)
	{
		a += 1;
		sum *= a;
	}
	cout << "Ответ" << sum << endl;
}