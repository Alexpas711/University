#include <iostream>
using namespace std;
void main()
{
	int a = 9;
	const int* pa = &a;
	cout << " * pa " << *pa << endl;
	int b = 20;
	pa = &b;
	cout << " * pa " << *pa << endl;


	int a2 = 99;
	int* const pa2 = &a2;
	*pa2 = 12;
	cout << " * pa2 " << *pa2 << endl;


	int a3 = 99;
	const int* const pa3 = &a3;
	cout << " * pa3 " << *pa3 << endl;
}