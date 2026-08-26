#ifndef MATRIX_H
#define MATRIX_H
namespace MatrixLib1 {
	extern int rows, cols;
	extern double data[10][10];
	extern double dataB[10][10];

	void create(int r, int c);
	void fill(double value);
	void set(int row, int col, double value);
	double get(int row, int col);
	void print();
	void operatorPlus(double a[10][10], double b[10][10], double result[10][10]);
	void operatorMultiplyMatrix(double a[10][10], double b[10][10], double result[10][10]);
	void operatorMultiplyNumber(double a[10][10], double number, double result[10][10]);
}
#endif