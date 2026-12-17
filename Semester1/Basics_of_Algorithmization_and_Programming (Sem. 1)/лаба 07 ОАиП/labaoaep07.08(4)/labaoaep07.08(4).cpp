#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	int a=0,b=0,c=0,d=0,n=0;
	for (n = 1000; n < 10000; ++n) {
		if ((n % 2 == 0) && (n % 7 == 0) && (n % 11 == 0))
		{
			a = n / 1000;
			b = n / 100 % 10;
			c = n/10 % 10;
			d = n%10;
			if ((a == b && c == d) || (a == c && b == d) || (a == d && c == b))
				if (a + b + c + d == 30) { cout << n; }
		}
	}
}