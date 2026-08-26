#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_CTYPE, "Russian");
	int target = 42;
	int offset = 3;
	if (target & (1 << offset)) {
		cout << "Бит " << offset << " установлен" << endl;
	}
	else {
		cout << "Бит " << offset << " равен 0" << endl;
	}
}