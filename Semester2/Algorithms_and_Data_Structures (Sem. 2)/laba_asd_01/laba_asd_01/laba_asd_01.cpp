#include <iostream>
#include <time.h>
using namespace std;

unsigned long long febf(short N) {
	unsigned long long c = 0, a = 0, b = 1;
	for (int i = 2; i <= N; i++) {
		c = a + b;
		a = b;
		b = c;
	}
	return b;
}

unsigned long long febr(short N) {
	if (N <= 1)
		return N;
	return febr(N - 1) + febr(N - 2);
}

int main() {
	setlocale(LC_CTYPE, "Russian");
	short N;
	cout << "Введите N: ";
	cin >> N;

	int start1 = time(0);
	cout << "Число Фибоначчи с помощью цикла: " << febf(N) << endl;
	int end1 = time(0);

	int minsec1 = difftime(end1, start1);
	int second1 = minsec1 % 60;
	int min1 = minsec1 / 60;
	cout << "Расчетное время циклом " << min1 << " минут " << second1 << " секунд" << endl;

	int start2 = time(0);
	cout << "Число Фибоначчи с помощью рекурсии: " << febr(N) << endl;
	int end2 = time(0);

	int minsec2 = difftime(end2, start2);
	int second2 = minsec2 % 60;
	int min2 = minsec2 / 60;
	cout << "Расчетное время рекурсией " << min2 << " минут " << second2 << " секунд";
}