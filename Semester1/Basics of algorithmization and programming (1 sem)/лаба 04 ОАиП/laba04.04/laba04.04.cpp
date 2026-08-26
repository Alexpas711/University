#include <iostream>
#include <windows.h>
void main()
{
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	char name[60],name1[60];
	puts("Как вас зовут? ");
	gets_s(name);
	printf("Привет, %s\n", name);
	puts("Как вам погода? ");
	gets_s(name1);
	printf("Мне тоже кажется, что погода %s\n", name1);
	printf("Хорошего вам дня, %s\n", name);
}

