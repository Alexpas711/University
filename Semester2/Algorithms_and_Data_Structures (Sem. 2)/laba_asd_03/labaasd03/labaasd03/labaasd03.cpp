#include <iostream>
#include <ctime>
using namespace std;

void bubbleSort(unsigned long long* a, unsigned long long n) {
	for (unsigned long long i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (a[j] > a[j + 1]) {
				swap(a[j], a[j + 1]);
			}
		}
	}
}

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

void quickSort(unsigned long long* mas, unsigned long long first, unsigned long long last) {
	unsigned long long mid, count;
	unsigned long long f = first, l = last;
	mid = mas[(f + l) / 2];
	do {
		while (mas[f] < mid) f++;
		while (mas[l] > mid) l--;
		if (f <= l) {
			count = mas[f];
			mas[f] = mas[l];
			mas[l] = count;
			f++;
			l--;
		}
	} while (f < l);
	if (first < l) quickSort(mas, first, l);
	if (f < last) quickSort(mas, f, last);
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
	unsigned long long* B = new unsigned long long[N];
	unsigned long long* C = new unsigned long long[N];
	unsigned long long* D = new unsigned long long[N];
	unsigned long long* E = new unsigned long long[N];

	for (unsigned long long i = 0; i < N; ++i) {
		B[i] = A[i];
		C[i] = A[i];
		D[i] = A[i];
		E[i] = A[i];
	}

	clock_t start, last;

	start = clock();
	bubbleSort(B, N);
	last = clock();
	for (unsigned long long i = 0; i < N; i++) cout << B[i] << " ";
	cout << endl;
	cout << "Пузырьковая сортировка: " << (double)(last - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
	system("pause");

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
	quickSort(E, 0, N - 1);
	last = clock();
	for (unsigned long long i = 0; i < N; i++) cout << E[i] << " ";
	cout << endl;
	cout << "Быстрая сортировка: " << (double)(last - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
	system("pause");
	delete[] A;
	delete[] B;
	delete[] C;
	delete[] D;
	delete[] E;
	return 0;
}
