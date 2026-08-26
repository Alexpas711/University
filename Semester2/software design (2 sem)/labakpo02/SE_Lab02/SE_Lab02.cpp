#include <iostream>
using namespace std;
int sub(int x, int y) {
	return x - y; 
};
int(*f) (int, int);

int main()
{
	setlocale(LC_CTYPE, "rus");

	int n = 11, X = 9 + n, Y = 10 + n, Z = 11 + n;
	float S = 12.0;

	bool b1 = true;  //b1 = 01
	bool b2 = false; //b2 = 00
	
	char letterE = 'a'; //letterE = 61
	char letterR = 'а'; //letterR = e0

	wchar_t letterEW = L'P'; // letterEW = 50 00
	wchar_t letterRW = L'П'; // letterRW = 1f 04

	short sh_a = X;  // DEC(20)  HEX(0014)
	short sh_b = -X; // DEC(-20)  1111 1111 1110 1100  FF EC

	short sh_min = 0x8000;  //sh_min = -32768, HEX(8000)
	short sh_max = 0x7fff;  //sh_max =  32767, HEX(7fff)


	unsigned short sh_min_un = 0x0;    //sh_min_un = 0, HEX(0)
	unsigned short sh_max_un = 0xffff; //sh_max_un = 65535, HEX(FF FF);
	

	int i_a = Y;  // DEC(21)  HEX(15)
	int i_b = -Y; // DEC(-21)  10010101  11101010  11101011  HEX(FF FF FF EB)
	

	int i_min = 0x80000000; //DEC(-2147483648)  HEX(80000000)
	int i_max = 0x7fffffff; //DEC(2147483647)  HEX(7fffffff)

	unsigned int i_min_un = 0x0; //HEX(0)
	unsigned int i_max_un = 0xffffffff; //DEC(4294967295)  HEX(FF FF FF FF)

	long l_a = Z; // DEC(22)  HEX(0x16)
	long l_b = -Z; // DEC(-22)  10010110  11101001  11101010  HEX(FF FF FF EA)

	long l_min = 0x80000000; //DEC(-2147483648)  HEX(80000000)
	long l_max = 0x7fffffff; //DEC(2147483647)  HEX(7fffffff)

	unsigned long l_min_un = 0x0; // HEX(0)
	unsigned long l_max_un = 0xffffffff; //DEC(4294967295)  HEX(ffffffff)

	float f_a = S; //   0.10000011.01110000000000000000000   -> 0x41 40 00 00   23.0 -> 10111 -> 1.0111 (4 знака) -> 4 + 127 -> 131 -> 10000011 -> 01110000000000000000000
	float f_b = -S; //  1.10000011.01110000000000000000000 -> 0x40 c1 00 00
	float INF = S / 0; // #INF
	float INFm = -S / 0; // -#INF
	double IND = sqrt(-18.0); // -#IND

	char c1 = 'p'; // c1 = 70
	wchar_t wc1 = L'п'; // wc1 = 043f
	short s1 = 11; // s1 = 0b
	int i1 = 110;  // i1 = 0x6E
	float f1 = 11.1; // f1 = 0x4131999A 0.10000010.01100001100110011001101 11 -> 1011 0.1 × 2 = 0.2 × 2 = 0.4 × 2 = 0.80 × 2 = 1.6  0.6 × 2 = 1.2  0.2 × 2 = 0.4   0.000110011001100... 3 + 127 = 130 -> 10000010
	double d1 = 11.0001; // d1 = 0x4026000d1b71758e

	char* yc1 = &c1; // 00 ef f6 b3
	wchar_t* ywc1 = &wc1; // 00 ef f6 a4
	short* ys1 = &s1; // 00 ef f6 98
	int* yi1 = &i1; // 00 ef f6 8c
	float* yf1 = &f1; // 00 ef f6 80
	double* yd1 = &d1; // 00 ef f6 70

	char* yc2 = yc1 + 3; // 00 ef f6 b6
	wchar_t* ywc2 = ywc1 + 3; // 00 ef f6 aa
	short* ys2 = ys1 + 3; // 00 ef f6 9e
	int* yi2 = yi1 + 3; // 00 ef f6 98
	float* yf2 = yf1 + 3; // 00 ef f6 8c
	double* yd2 = yd1 + 3; // 00 ef f6 88

	char& rc1 = c1; // ссылка на char
	wchar_t& rwc1 = wc1; // ссылка на wchar_t 
	short& rs1 = s1; // ссылка на short 
	int& ri1 = i1; // ссылка на int 
	float& rf1 = f1; // ссылка на float 
	double& rd1 = d1; // ссылка на double

	f = sub; //00231840
	int (*&rf)(int, int) = f;   //00CD1BAA
	int n21 = f(13, 12);

	cout << n21;

	return 0;

}