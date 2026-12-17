#include <iostream>
using namespace std;
int main() {
	setlocale(LC_CTYPE, "Rus");
	int N;
	cout << "Введите N: ";
	cin >> N;
	int* arr = new int[N];
	cout << "Заполните массив: ";
	for (int i = 0; i < N; i++) {
		cin >> arr[i];
	}
	int* index = new int[N];
	int* step = new int[N];

	for (int i = 0; i < N; i++) {
		step[i] = 1;
		index[i] = -1;
		for (int j = 0; j < i; j++) {
			if (arr[j] < arr[i] && step[j] + 1 > step[i]) {
				step[i] = step[j] + 1;
				index[i] = j;
			}
		}
	}

	int beststep = 0;
	for (int i = 0; i < N; i++) {
		if (step[i] >= step[beststep]) {
			beststep = i;
		}
	}

	cout << "Длина максимальной последовательности: " << step[beststep] << endl;

	int* result = new int[step[beststep]];
	int indexlast = step[beststep] - 1;
	for (int i = beststep; i != -1; i = index[i]) {
		result[indexlast] = arr[i];
		indexlast--;
	}

	for (int i = 0; i < step[beststep]; i++) {
		cout << result[i] << " ";
	}
	cout << endl;

	delete[] result;
	delete[] index;
	delete[] arr;
	delete[] step;
}