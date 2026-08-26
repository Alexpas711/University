#include <iostream>
using namespace std;
void summer()
{
	cout << "Это лето";
}
void winter()
{
	cout << "Это зима";
}
void spring()
{
	cout << "Это весна";
}
void autumn()
{
	cout << "Это осень";
}
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int n;
	void (*para)() = nullptr;
		cout << "Введите месец ( Выйти с программы 13): ";
		cin >> n;
		if (n == 1 || n == 2 || n == 12)
			para = winter;
		else if (3 <= n && n <= 5)
			para = spring;
		else if (6 <= n && n <= 8)
			para = summer;
		else if (9 <= n && n <= 11)
			para = autumn;
		else
			cout << "Месяц введён неправильно";
		para();
		cout << endl;
}
