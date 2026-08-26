#include <iostream>
#include "stdafx.h"
using namespace std;

int main()
{
	setlocale(LC_CTYPE, "Russian");
	int ddmmyyyy, date, month, year, ddmm, dateBirthday, monthBirthday;
	cout << "Введите дату в формате ДДММГГГГ: ";
	cin >> ddmmyyyy;
	cout << "Введите дату вашего дня рождения в формате ДДММ: ";
	cin >> ddmm;
	date = ddmmyyyy / 1000000;
	month = (ddmmyyyy / 10000) % 100;
	year = ddmmyyyy % 10000;
	dateBirthday = ddmm / 100;
	monthBirthday = ddmm % 100;
	int NumberOfMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (leapyear(year)) {
		NumberOfMonth[1] = 29;
	}
	if (month < 1 || month > 12 || date < 1 || date > NumberOfMonth[month - 1]) {
		cout << "Ошибка ввода" << endl;
		return 0;
	}
	if (monthBirthday < 1 || monthBirthday > 12 || dateBirthday < 1 || dateBirthday > NumberOfMonth[monthBirthday - 1]) {
		cout << "Ошибка ввода" << endl;
		return 0;
	}
	cout << "День: ";
	cout << date << endl;
	cout << "Месяц: ";
	cout << month << endl;
	cout << "Год: ";
	cout << year << endl;
	cout << "День рождения: ";
	cout << dateBirthday << endl;
	cout << "Месяц рождения: ";
	cout << monthBirthday << endl;
	if (leapyear(year)) {
		cout << "Год високосный" << endl;
	}
	else {
		cout << "Год невисокосный" << endl;
	}
	int numberday = DayOfYear(date, month, year);
	int numberbirthday = DayOfYear(dateBirthday, monthBirthday, year);
	int days = leapyear(year) ? 366 : 365;

	cout << "Порядковый номер введенного дня: " << numberday << endl;

	int NumberOfMonthNext[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (leapyear(year + 1)) NumberOfMonthNext[1] = 29;

	int daybirthday;
	if (numberbirthday >= numberday) {
		daybirthday = numberbirthday - numberday;
	}
	else {
		int bdayNextYear = 0;
		for (int i = 0; i < monthBirthday - 1; i++)
			bdayNextYear += NumberOfMonthNext[i];
		bdayNextYear += dateBirthday;
		daybirthday = (days - numberday) + bdayNextYear;
	}
	cout << "До ближайшего дня рождения : " << daybirthday << endl;


	cout << "Название месяца: " << MonthName(month) << ", порядковый номер: " << month << endl;

	int dayNumber;
	cout << "Введите порядковый номер дня в году: ";
	cin >> dayNumber;

	if (dayNumber < 1 || dayNumber > days) {
		cout << "Ошибка: порядковый номер дня вне диапазона" << endl;
		return 0;
	}

	int resultDay, resultMonth;
	Datefromday(dayNumber, year, resultDay, resultMonth);
	cout << "Дата: " << resultDay << " " << MonthName(resultMonth) << " " << year << endl;

	system("pause");
}