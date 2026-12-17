#include <iostream>

int main()
{
	using namespace std;
	setlocale(LC_CTYPE, "Russian");
	float radiusball, diagonal1, diagonal2, Square, side, radiusdiamond;
	cout << "Введите радиус шара: ";
	cin >> radiusball;
	cout << "Введите первую диагональ ромба: ";
	cin >> diagonal1;
	cout << "Введите вторую диагональ ромба: ";
	cin >> diagonal2;
	Square = (diagonal1 * diagonal2) / 2;
	cout << "Площадь ромба составляет: " << Square << endl;
	side = sqrt(pow(diagonal1 / 2, 2) + pow(diagonal2 / 2, 2));
	cout << "Сторона ромба составляет: " << side << endl;
	radiusdiamond = Square / (2 * side);
	cout << "Радиус вписанной в ромб окружности составляет: " << radiusdiamond << endl;
	if (radiusdiamond < radiusball) {
		cout << "Вывод: Шар не пройдет в отверстие в форме ромба" << endl;
	} else {
		cout << "Вывод: Шар пройдет в отверстие в форме ромба" << endl;
	}
	return 0;
}