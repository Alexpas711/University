#include "stdafx.h"

void Datefromday(int dayOfYear, int year, int& day, int& month) {
    int NumberOfMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if (leapyear(year)) NumberOfMonth[1] = 29;
    month = 1;
    while (dayOfYear > NumberOfMonth[month - 1]) {
        dayOfYear -= NumberOfMonth[month - 1];
        month++;
    }
    day = dayOfYear;
}