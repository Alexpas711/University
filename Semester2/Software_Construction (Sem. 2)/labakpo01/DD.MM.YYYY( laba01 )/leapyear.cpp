#include "stdafx.h"

bool leapyear(int year) {
	return  (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}