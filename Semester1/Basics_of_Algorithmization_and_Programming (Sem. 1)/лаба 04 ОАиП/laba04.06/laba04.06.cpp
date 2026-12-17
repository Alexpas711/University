#include <iostream>
#include <stdio.h>
#include <conio.h>
void main()
{
	float x = 3, b, S;
	setlocale(LC_CTYPE, "Russian");
	printf("Пусть высота ровна x\n");
	printf("Тогда 2x основание \n");
	printf("Площадь прямоугольника равна x*2x\n");
	printf("Периметр равен 2x*2+x*2\n");
	printf("Находим x из уравнения 2x^2=6x\n");
	printf("x=3\n");
	b = 2 * x;
	S = b * x;
	printf("Основание равно %f\n", b);
	printf("Площадь равна %f\n", S);
	_getch();
}

