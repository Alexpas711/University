#include <iostream>
#include <cmath>
int main()
{
	setlocale(LC_ALL, "rus");
	double a, b, c, D,x1, x2,x;
	std::cout << "Ввделите a b c" << std::endl;
	std::cout << "a=";
	std::cin >> a;
	std::cout << "b=";
	std::cin >> b;
	std::cout << "c=";
	std::cin >> c;
	D = pow(b, 2) - 4 * a * c;
	
	std::cout << "Дискриминант равен: " << D << std::endl;
		if (D < 0)
	{
			std::cout << "Уровнение не имеет решение" << std::endl;
	}
		else
		{
			if (D > 0)
			{
				std::cout << "Уровнение имеет два корня" << std::endl;
				x1 = (-b + sqrt(D)) / (2 * a);
				x2 = (-b - sqrt(D)) / (2 * a);
				std::cout << "x1=" << x1 << std::endl;
				std::cout << "x2=" << x2 << std::endl;

			}
			else
			{
				std::cout << "Уровнение имеет один корень" << std::endl;
				x = -b / 2 * a;
				std::cout << "x=" << x << std::endl;
			}
		}
		return 0;	
}
