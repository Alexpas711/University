#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	float a, b, c, d, i=0;
	for (a = 0; a <= 2; ++a) {
		for (b = 0; b <= 5; ++b) {
			for (c = 0; c <= 20; ++c) {
				for (d = 0; d <= 50; ++d) {
					if (a * 2 + b * 5 + c * 20 + d * 50) {
						i=i+1;
					}
				}
			}
		} 
	}
	cout << "R=" << i << endl;
}