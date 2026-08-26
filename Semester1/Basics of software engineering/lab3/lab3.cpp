#include <iostream>
//PasevichAlex2007
//Windows1251 50 61 73 65 76 69 63 68 41 6С 65 78 32 30 30 37
//UTF-8 50 61 73 65 76 69 63 68 41 6С 65 78 32 30 30 37
//UTF-16 0050 0061 0073 0065 0076 0069 0063 0068 0041 006С 0065 0078 0032 0030 0030 0037

//ПасевичАлексей2007
//Windows1251 CF E0 F1 E5 E2 E8 F7 C0 EB E5 EA F1 E5 E9 32 30 30 37
//UTF-8 D09F D0B0 D181 D0B5 D0B2 D0B8 D187 D090 D0BB D0B5 D0BA D181 D0B5 D0B9 32 30 30 37 
//UTF-16 041F 0430 0441 0435 0432 0438 0447 0410 043B 0435 043A 0441 0435 0439 0032 0030 0030 0037

//Пасевич2007Alex
//Windows1251 CF E0 F1 E5 E2 E8 F7 32 30 30 37 41 6С 65 78
//UTF-8 D09F D0B0 D181 D0B5 D0B2 D0B8 D187 32 30 30 37 41 6С 65 78
//UTF-16 041F 0430 0441 0435 0432 0438 0447 0032 0030 0030 0037 0041 006C 0065 0778
 
int main()
{
	int number = 0x12345678;
	char hello[] = "Hello, ";
	char lfie[] = "PasevichAlex2007";
	char rfie[] = "ПасевичАлексей2007";
	char lr[] = "Пасевич2007Alex";
	wchar_t Lfie[] = L"PasevichAlex2007";
	wchar_t Rfie[] = L"ПасевичАлексей2007";
	wchar_t LR[] = L"Пасевич2007Alex";
	std::cout << hello << lfie << std::endl;
	return 0;
}