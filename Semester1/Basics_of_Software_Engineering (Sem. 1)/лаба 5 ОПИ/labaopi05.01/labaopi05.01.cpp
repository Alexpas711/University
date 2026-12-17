#include <iostream>
#include <windows.h>
using namespace std;
int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_CTYPE, "Russian");
	int k;
	char X1 = 0, X2 = 0;
	unsigned char Y1 = 0, Y2 = 0;
	char Z = 0;
	cout << "Выберите действие: " << endl;
	cout << "1 - Разность кодов строчной и прописной латинской буквы" << endl;
	cout << "2 - Разность  кодов строчной и прописной русской буквы" << endl;
	cout << "3 - Вывод кода цифры" << endl;
	cout << "4 - Выход из программы" << endl;
	cin >> k;
	switch (k)
	{
	case 1: {
		cout << "Введите вторую прописную латинскую букву вашей фамилии:" << endl;
		cin >> X1;
			if ('A' <= X1 && X1 <= 'Z') {
					cout << "Введите вторую строчную латинскую букву вашей фамилии:" << endl;
					cin >> X2;
					if ('a' <= X2 && X2 <= 'z') {
							cout << "Разница значений кодов буквы в прописном и строчном написании:" << X2 - X1 << endl;
					}
				else {
					cout << "Ошибка ввода";
				}
			}
			else {
				cout << "Ошибка ввода";
			}
		break;
		}
	case 2: {
		cout << "Введите вторую прописную русскую букву вашего имени:" << endl;
		cin >> Y1;
		if (0xC0 <= Y1 && Y1 <=0xDF )
		{ 
		cout << "Введите вторую строчную русскую букву вашего имени:" << endl;
		cin >> Y2;
		if (0xE0 <= Y2 && Y2 <= 0xFF) {
			cout << "Разница значений кодов буквы в прописном и строчном написании:" << Y2 - Y1 << endl;
		}
		else {
			cout << "Ошибка ввода" << endl;
		}
		}
		else {
			cout << "Ошибка ввода" << endl;
		}
		break;
	}
	case 3: {
		cout << "Введите количество букв имени (цифра):" << endl;
		cin >> Z;
		if (48 <=Z && Z<= 57) {
		cout << "Код цифры " << Z << ": " << (int)Z << endl;
		}
		else {
			cout << "Ошибка ввода" << endl;
		}
		break;
	}
	case 4: {
		cout << "Выход из программы" << endl;
		return 0;
		break;
	}
	default: {
		cout << "Ошибка ввода" << endl;
		break;
	}
		   return 0;
	}
}