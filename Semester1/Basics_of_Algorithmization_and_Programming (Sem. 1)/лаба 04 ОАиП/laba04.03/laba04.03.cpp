#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdio.h>
#include <conio.h>
#include <cmath>
void main()
{
	double s, w, v ;
	float a, b, j, t;
	setlocale(LC_CTYPE, "Russian");
	printf("\n\tВведите a:\n");
	scanf("%f", &a);
	printf("\n\tВведите b:\n");
	scanf("%f", &b);
	printf("\n\tВведите j:\n");
	scanf("%f", &j);
	printf("\n\tВведите t:\n");
	scanf("%f", &t);
	s = sqrt(t * a / t + 1) + 4 * exp(2 * b);
	w = s * a / (1 + 0.1 * a);
	v = s + j * sqrt(pow(a, 2) + pow(b, 2));
	printf("s= %f\n", s);
	printf("w= %f\n", w);
	printf("v= %f\n", v);
	printf("\n... Press key");
	_getch();
}
