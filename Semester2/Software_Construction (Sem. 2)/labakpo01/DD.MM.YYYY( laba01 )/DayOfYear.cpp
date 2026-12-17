#include "stdafx.h"

int DayOfYear(int date, int month, int year) {
	int NumberOfMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	int NumberOfDay = 0;

	if (leapyear(year)) {
		NumberOfMonth[1] = 29;
	}
	for (int i = 0; i < month - 1; i++) {
		NumberOfDay += NumberOfMonth[i];
	}
	NumberOfDay += date;
	return NumberOfDay;
}