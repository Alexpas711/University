#include <iostream>
#include <stdio.h>
int main() {
	setlocale(LC_CTYPE, "Russian");
	FILE* F1;
	FILE* F2;
	errno_t err;
	char mas[50];
	const char* str[] = {"Пружаны","Волковыск","Слоним","Ивацевичи","Лида","Берёза"};
	err = fopen_s(&F1, "F1.txt", "w");

	if (err != NULL) {
		printf("Не удается создать файл");
		return EXIT_FAILURE;;
	}
	for (int i = 0; i < 6; i++)
		fprintf_s(F1, "%s\n", str[i]);
	fclose(F1);

	err = fopen_s(&F1, "F1.txt", "r");

	if (err != NULL) {
		printf("Не удается создать файл");
		return EXIT_FAILURE;;
	}

	err = fopen_s(&F2, "F2.txt", "w");

	if (err != NULL) {
		printf("Не удается создать файл");
		return EXIT_FAILURE;
	}
	while (fgets(mas, sizeof(mas), F1) != NULL) {
		int t = 0;
		while (mas[t] != '\0' && mas[t] != '\n')
			t++;
		if (mas[t] == '\n')
			mas[t] = '\0';
		if (mas[t - 1] == 'а') {
			fprintf_s(F2, "%s\n", mas);
			printf("%s\n", mas);
		}
	}
	fclose(F1);
	fclose(F2);
}