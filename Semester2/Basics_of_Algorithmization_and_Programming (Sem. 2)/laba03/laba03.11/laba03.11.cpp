#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
class True {
public:
	static int numbertrue;
};
int True::numbertrue = 0;
int main() {
	setlocale(LC_CTYPE, "Russian");
	cout << "___Математическая игра___\n";
	cout << "Правила:\n";
	cout << "1. Ответом должно быть целое число\n";
	cout << "2. За правильный ответ дается 1 очко. За неправильный дается 0\n";
	cout << "Сложение:\n";
	int a, b, c;
	int answer;
	int number = 0; // глобальная переменная
	srand(time(0));
	for (int i = 0; i < 3; i++) {
		number++;
		b = rand() % 100;
		c = rand() % 100;
		cout << b << " + " << c << " = ";
		cin >> answer;
		a = b + c;
		if (a == answer) {
			True::numbertrue++;
		}
 	}
	cout << "Вычитвние:\n";
	for (int i = 0; i < 3; i++) {
		number++;
		b = rand() % 100;
		c = rand() % 100;
		cout << b << " - " << c << " = ";
		cin >> answer;
		a = b - c;
		if (a == answer) {
			True::numbertrue++;
		}
	}
	cout << "Умножение:\n";
	for (int i = 0; i < 3; i++) {
		number++;
		b = rand() % 10;
		c = rand() % 10;
		cout << b << " * " << c << " = ";
		cin >> answer;
		a = b * c;
		if (a == answer) {
			True::numbertrue++;
		}
	}
	cout << "Количество вопросов: " << number << endl;
	cout << "Количество правильных вопросов: " << True::numbertrue << endl;
}