#include <iostream>
#include <climits>
using namespace std;

int matrix[9][9] = {
	{0, 7, 10, 0, 0, 0, 0, 0, 0},
	{7, 0, 0, 0, 0, 9, 27, 0, 0},
	{10, 0, 0, 0, 31, 8, 0, 0, 0},
	{0, 0, 0, 0, 32, 0, 0, 17, 21},
	{0, 0, 31, 32, 0, 0, 0, 0, 0},
	{0, 9, 8, 0, 0, 0, 0, 11, 0},
	{0, 27, 0, 0, 0, 0, 0, 0, 15},
	{0, 0, 0, 17, 0, 11, 0, 0, 15},
	{0, 0, 0, 21, 0, 0, 15, 15, 0}
};

void way(int matrix[9][9], int start) {
	int length[9];
	bool visit[9] = { false };
	for (int i = 0; i < 9; i++) {
		length[i] = INT_MAX;
	}
	length[start] = 0;
	for (int i = 0; i < 9; i++) {
		int minlength = INT_MAX;
		int minindex = -1;
		for (int j = 0; j < 9; j++) {
			if (!visit[j] && length[j] < minlength) {
				minindex = j;
				minlength = length[j];
			}
		}
		visit[minindex] = true;
		for (int j = 0; j < 9; j++)
			if (matrix[minindex][j] && !visit[j] && length[minindex] != INT_MAX && length[minindex] + matrix[minindex][j] < length[j])
				length[j] = length[minindex] + matrix[minindex][j];
	}
	cout << "кратчайшие расстояния до вершин: \n";
	for (int i = 0; i < 9; i++)
		cout << char(i + 'A') << ": " << length[i] << endl;
}
int main() {
	setlocale(LC_CTYPE, "rus");
	char symbol;
	cout << "Введите символ вершины (A - I) : ";
	cin >> symbol;
	if (symbol >= 'A' && symbol <= 'I') {
		int start = symbol - 'A';
		way(matrix, start);
	}
	else {
		cout << "Ошибка ввода";
	}
}