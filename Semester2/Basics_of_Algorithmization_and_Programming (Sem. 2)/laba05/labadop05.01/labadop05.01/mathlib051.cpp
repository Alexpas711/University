#include "mathlib051.h"
#include <iostream>
using namespace std;
namespace MatrixLib1 {
	int rows, cols;
	double data[10][10];
	double dataB[10][10];

	void create(int r, int c) {
		rows = r;
		cols = c;
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				data[i][j] = 0;
	}
	void fill(double value) {
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				data[i][j] = value;
	}
	void set(int row, int col, double value) {
		data[row][col] = value;
	}
	double get(int row, int col) {
		return data[row][col];
	}
	void print() {
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++)
				cout << data[i][j] << "\t";
			cout << endl;
		}
	}
	void operatorPlus(double a[10][10], double b[10][10], double result[10][10]) {
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result[i][j] = a[i][j] + b[i][j];
	}
	void operatorMultiplyMatrix(double a[10][10], double b[10][10], double result[10][10]) {
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++) {
				result[i][j] = 0;
				for (int k = 0; k < cols; k++)
					result[i][j] += a[i][k] * b[k][j];
			}
	}
	void operatorMultiplyScalar(double a[10][10], double scalar, double result[10][10]) {
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result[i][j] = a[i][j] * scalar;
	}
}