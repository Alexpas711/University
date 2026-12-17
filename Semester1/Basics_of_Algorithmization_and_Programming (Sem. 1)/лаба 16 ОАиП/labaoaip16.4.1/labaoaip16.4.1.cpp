#include <cstring>
#include <iostream>
using namespace std;
char* massiv(char* s);
void matrix(int** A, int N, int M);
int main(void)
{
	setlocale(LC_CTYPE, "Russian");
	int choice;
	do
	{
		cout << "Выберите вариант работы" << endl;
		cout << "1 - с матрицей" << endl;
		cout << "2 - с одномерным массивом" << endl;
		cout << "3 - выход" << endl;
		cin >> choice;
		switch (choice)
		{


		case 1:  int** A, N, M, i, j;
			cout << "Введите число строк матрицы ";
			cin >> N;
			cout << "Введите чиcло столбцов ";
			cin >> M;
			A = new int* [N];
			for (i = 0; i < N; i++)
				A[i] = new int[M];
			for (i = 0; i < N; i++)
				for (j = 0; j < M; j++)
				{
					cout << "Введите A[" << i << "],[" << j << "]= ";
					cin >> *(*(A + i) + j);
				}
			matrix(A, N, M);
			for (i = 0; i < N; i++)
				delete[] A[i];
			delete[] A;
			break;


		case 2: {
			char s[256];
			cout << "Введите слово: ";
			cin >> s;
			char* count = massiv(s);
			cout << count << endl;
			delete[] count;
			break;
		}


		case 3:  break;
		}
	} while (choice != 3);
}


void matrix(int **A, int N, int M)
{
	int m, i, j, sum=0;
	m = A[0][0];
	for (i = 0; i < N; i++)
		for (j = 0; j < M; j++)
			if (*(*(A + i) + j) > m)
				m = *(*(A + i) + j);
	cout << "Результат = " << m << endl;
	cout << "Позиция = ";
	for (i = 0; i < N; i++)
		for (j = 0; j < M; j++)
			if (*(*(A + i) + j) == m)
				cout << "[" << i << "][" << j << "]" << endl;
	for (i = 0; i < N; i++)
		for (j = 0; j < M; j++)
			if (j < i)
				sum += *(*(A + i) + j);
	cout << "sum = " << sum << endl;
}


char* massiv(char* s) 
{
	int ccc;
	int cc = strlen(s);
	char* ps;
	for (ccc = 0, ps = s; *ps != 0; ps++)
		if (*ps == 'c')
			ccc++;
	int c = cc + ccc;

	char* ss = new char[c + 1];
	int j = 0;
	for (int i = 0; i < cc; i++) {
		ss[j++] = s[i];
		if (s[i] == 'c') {
			ss[j++] = '*';
		}
	}
	ss[j] = '\0'; 
	return ss;
}