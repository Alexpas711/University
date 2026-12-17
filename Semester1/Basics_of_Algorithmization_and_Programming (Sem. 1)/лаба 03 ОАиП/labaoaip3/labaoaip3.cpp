#include <iostream>
#include <cmath>
#include <stdio.h>
#include <conio.h>
#include <numbers>
void main()
{
	double t, u, a = 0, b = 0;
	setlocale(LC_CTYPE, "Russian");
	printf("\n Введите a= ");
	scanf_s(" %f", &a);
	b = pow(4.5, -4);
	t = a * exp((-2) * b) - sqrt(1 + a);
	u = log(1 + 20 * b) / (1 + a);
	printf("\n t=  %f", t);
	printf("\n u=  %f", u);
	void;
}