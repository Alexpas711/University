#include <iostream>
using namespace std;
void main()
{
	int a = 9;
	const int* pa = &a;
	*pa = 12; // ошибка (нельзя менять значе-ние переменной а)
	int b = 20;
	pa = &b;


	int a = 99;
	int* const pa = &a;
	int b = 44;
	pa = &b; // ошибка (константный указатель ме-нять нельзя)
	*pa = 12;


	int a = 99;
	const int* const pa = &a;
	*pa = 33; // ошибка (нельзя менять содержимое переменной а)
	int b = 44;
	pa = &b; // ошибка (кон-стантный указатель на константу менять нельзя)
}