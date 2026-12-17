#include <iostream>
#include <tchar.h>
using namespace std;
typedef unsigned char day;
typedef unsigned char month;
typedef unsigned char year;
struct Date
{
	day dd;
	month mm;
	year yyyy;
};
bool operator > (Date a, Date b) {
	return ((a.yyyy > b.yyyy) || ((a.yyyy == b.yyyy) && (a.mm > b.mm)) || ((a.yyyy == b.yyyy) && (a.mm == b.mm) && (a.dd > b.dd)));
}
bool operator < (Date a, Date b) {
	return ((a.yyyy < b.yyyy) || ((a.yyyy == b.yyyy) && (a.mm < b.mm)) || ((a.yyyy == b.yyyy) && (a.mm == b.mm) && (a.dd < b.dd)));
}
bool operator == (Date a, Date b) {
	return(a.dd == b.dd && a.mm == b.mm && a.yyyy == b.yyyy);
}
int _tmain(int argc, _TCHAR* argv[]) {
	setlocale(LC_CTYPE, "Russian");
	Date date1 = { 7, 1, 256 }; // разные года
	Date date2 = { 7, 2, 1993 };
	Date date3 = { 7, 1, 512 };

	if (date1 < date2)
		cout << "истина" << endl;
	else
		cout << "ложь" << endl;

	if (date1 > date2)
		cout << "истина" << endl;
	else
		cout << "ложь" << endl;

	if (date1 == date2)
		cout << "истина" << endl;
	else
		cout << "ложь" << endl;

	if (date1 == date3)
		cout << "истина" << endl; // пакажет истину, так как 256 % 256 = 0 и 512 % 256 = 0 ПОЭТОМУ НАДО ИСПОЛЬЗОВАТЬ short
	else
		cout << "ложь" << endl;
}