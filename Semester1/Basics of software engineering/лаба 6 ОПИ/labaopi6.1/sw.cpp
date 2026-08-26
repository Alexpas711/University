#include "sw.h"
void sw()
{
	setlocale(LC_ALL, "Rus");

	int choice;

	cout << "Выберите действие: " << endl;
	cout << "1 - Разность кодов строчной и прописной латинской буквы" << endl;
	cout << "2 - Разность  кодов строчной и прописной русской буквы" << endl;
	cout << "3 - Вывод кода цифры" << endl;
	cout << "4 - Выход из программы" << endl;
	cin >> choice;

	switch (choice)
	{
	case 1:
		latin();
		break;
	case 2:
		rus(); 
		break;
	case 3:
		code(); 
		break;
	case 4:
		break;
	default:
		cout << "Ошибка: неверный выбор";
		break;
	}
}