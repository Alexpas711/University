#include <iostream>
#include <stdio.h>
int main() {
	setlocale(LC_CTYPE, "Rus");
	FILE* f;
	FILE* f2;
	errno_t err;
	int A[10] = { 1, 3, 6, 6, 6, 7, 8, 9, 3, 11 };
	int mas[10];
	int podschet[10] = { 0 };
	err = fopen_s(&f, "fileA.txt", "w");
	if (err != NULL) {
		perror("Невозможно создать файл\n");
		return EXIT_FAILURE; 
	}
	for (int i = 0; i < 10; i++) {
		fprintf(f, "%d ", A[i]);
	}
	printf("Данные записаны в файл fileA.txt\n");
	fclose(f);
	err = fopen_s(&f, "fileA.txt", "r");
	if (err != NULL) {
		perror("Невозможно создать файл\n");
		return EXIT_FAILURE; 
	}

	for (int i = 0; i < 10; i++) 
		fscanf_s(f, "%d", &mas[i]); 
	fclose(f);
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
			if (mas[i] == mas[j])
				podschet[i]++;

	err = fopen_s(&f2, "fileB.txt", "w");
	if (err != NULL) {
		perror("Невозможно создать файл\n");
		return EXIT_FAILURE; 
	}
	for (int i = 0; i < 10; i++) {
		if(podschet[i] == 1)
		fprintf(f2, "%d ", mas[i]);
	}
	printf("fileB заполнен\n");
	fclose(f2);
}