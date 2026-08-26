#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int a, b, c;
	puts("Пойдёшь гулять?(1-да, 2-нет, 3-не получается)");
	cin >> a;
	switch (a)
	{
	case 1: puts("Отлично, куда? (1-парк, 2-цирк, 3-центр)");
		cin >> b;
		switch (b)
		{
		case 1: puts("Классно, сегодня хорошая погода"); break;
		case 2: puts("Я думаю, что это будет весело"); break;
		case 3: puts("Пошли, там открылся новый магазин"); break;
		}
		break;
	case 2: puts("Жаль, тогда в другой раз"); break;
	case 3: puts("Почему?(1-болею,2-работаю,3-не хочу)"); 
		cin >> c;
		switch (c)
		{
		case 1: puts("Жаль, тогда выздоравливай"); break;
		case 2: puts("Тогда я тебе помогу"); break;
		case 3: puts("Жаль"); break;
		}
		break;
	default: puts("Некорректный вариант"); break;
	}
	return 0;
}