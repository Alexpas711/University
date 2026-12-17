#include <iostream>
#include <ctime>
using namespace std;

void insertionSort(unsigned long long* a, unsigned long long N) {
	for (unsigned long long i = 1; i < N; i++) {
		unsigned long long buff = a[i];
		unsigned long long j;
		for (j = i - 1; j >= 0 && a[j] > buff; j--)
			a[j + 1] = a[j];
		a[j + 1] = buff;
	}
}

void selectionSort(unsigned long long* a, unsigned long long N) {
	for (unsigned long long i = 0; i < N; i++) {
		unsigned long long min = i;
		for (unsigned long long j = i + 1; j < N; j++)
			min = (a[j] < a[min]) ? j : min;
		if (i != min) {
			unsigned long long buf = a[i];
			a[i] = a[min];
			a[min] = buf;
		}
	}
}

void Shell(unsigned long long* a, unsigned long long N) {
	unsigned long long d = N, count;
	d = d / 2;
	while (d > 0) {
		for (unsigned long long i = 0; i < N - d; i++) {
			long long j = i; 
			while (j >= 0 && a[j] > a[j + d]) {
				count = a[j];
				a[j] = a[j + d];
				a[j + d] = count;
				j--; 
			}
		}
		d = d / 2;
	}
}


int main() {
	setlocale(LC_CTYPE, "Russian");
	unsigned long long N;
	cout << "Введите количество чисел для генерации: ";
	cin >> N;

	if (N < 1) {
		cout << "Ошибка ввода" << endl;
	}

	unsigned long long* A = new unsigned long long[N];
	for (int i = 0; i < N; i++) {
		A[i] = rand();
		cout << A[i] << " ";
	}
	unsigned long long* C = new unsigned long long[N];
	unsigned long long* D = new unsigned long long[N];
	unsigned long long* E = new unsigned long long[N];

	for (unsigned long long i = 0; i < N; ++i) {
		C[i] = A[i];
		D[i] = A[i];
		E[i] = A[i];
	}

	clock_t start, last;

	start = clock();
	insertionSort(C, N);
	last = clock();
	for (unsigned long long i = 0; i < N; i++) cout << C[i] << " ";
	cout << endl;
	cout << "Сортировка вставками: " << (double)(last - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
	system("pause");

	start = clock();
	selectionSort(D, N);
	last = clock();
	for (unsigned long long i = 0; i < N; i++) cout << D[i] << " ";
	cout << endl;
	cout << "Сортировка выбором: " << (double)(last - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
	system("pause");

	start = clock();
	Shell(E, N);
	last = clock();
	for (unsigned long long i = 0; i < N; i++) cout << E[i] << " ";
	cout << endl;
	cout << "Сортировка Шелла: " << (double)(last - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
	system("pause");
	delete[] A;
	delete[] C;
	delete[] D;
	delete[] E;
	return 0;
}
