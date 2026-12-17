#include <iomanip> 
#include <iostream>  
#include <stdio.h>  
#include <conio.h>  
void main()
{
	setlocale(LC_CTYPE, "Russian"); 
	using namespace std;
	char c, probel; probel = ' ';  
	cout << "Введите символ "; cin >> c;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(1) << setfill(c) << c << endl;
	cout << setw(34) << setfill(probel) << probel;
	cout << setw(3) << setfill(c) << c << endl;
	cout << setw(33) << setfill(probel) << probel;
	cout << setw(5) << setfill(c) << c << endl;
	cout << setw(34) << setfill(probel) << probel;
	cout << setw(3) << setfill(c) << c << endl;
	cout << setw(35) << setfill(probel) << probel;
	cout << setw(1) << setfill(c) << c << endl;

	int A, B, C, sum;  
	cout << "Введите количество сбитых самолётов: "; cin >> A;
	cout << "Введите количество сбитых ракет: "; cin >> B;
	cout << "Введите количество сбитых спутников: "; cin >> C;
	sum = 50 * A + 100 * B + C * 200; 
	cout << "Количество набраных баллов: " << sum << endl;

	printf("Введите через знак пробела количество сбитых самолётов, ракет, спутников: ");
	scanf_s("%d %d %d", &A, &B, &C);
	sum = 50 * A + 100 * B + C * 200; 
	printf("Количество набраных баллов: %d\n", sum);


}