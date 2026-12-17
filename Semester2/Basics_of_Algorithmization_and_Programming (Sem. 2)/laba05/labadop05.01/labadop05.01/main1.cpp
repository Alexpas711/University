#include <iostream>
#include "mathlib051.h"
using namespace std;
int main() {
	setlocale(LC_CTYPE, "Russian");
	double A[10][10], B[10][10], R[10][10];
	int r, c;

	cout << "Введите количество строк: ";
	cin >> r;
	cout << "Введите количество столбцов: ";
	cin >> c;
	MatrixLib1::rows = r;
	MatrixLib1::cols = c;

	cout << "\nВведите элементы матрицы A:" << endl;
	for (int i = 0; i < r; i++)
		for (int j = 0; j < c; j++) {
			cout << "A[" << i << "][" << j << "] = ";
			cin >> A[i][j];
			MatrixLib1::set(i, j, A[i][j]);
		}

	cout << "\nМатрица A:" << endl;
	MatrixLib1::print();

	cout << "\nВведите элементы матрицы B:" << endl;
	for (int i = 0; i < r; i++)
		for (int j = 0; j < c; j++) {
			cout << "B[" << i << "][" << j << "] = ";
			cin >> B[i][j];
		}

	cout << "\nМатрица B:" << endl;
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++)
			cout << B[i][j] << "\t";
		cout << endl;
	}
	cout << "\nПроверка get(0,0) = " << MatrixLib1::get(0, 0) << endl;

	cout << "\nПроверка fill(0):" << endl;
	MatrixLib1::fill(0);
	MatrixLib1::print();

	for (int i = 0; i < r; i++)
		for (int j = 0; j < c; j++)
			MatrixLib1::set(i, j, A[i][j]);

	cout << "\nA + B:" << endl;
	MatrixLib1::operatorPlus(A, B, R);
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++)
			cout << R[i][j] << "\t";
		cout << endl;
	}

	cout << "\nA * B:" << endl;
	MatrixLib1::operatorMultiplyMatrix(A, B, R);
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++)
			cout << R[i][j] << "\t";
		cout << endl;
	}

	double number;
	cout << "\nВведите скаляр: ";
	cin >> number;
	cout << "A * " << number << ":" << endl;
	MatrixLib1::operatorMultiplyNumber(A, number, R);
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++)
			cout << R[i][j] << "\t";
		cout << endl;
	}

	return 0;
}