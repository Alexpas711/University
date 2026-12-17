#include <iostream>
#include "stdio.h"

int main()
{
    setlocale(LC_ALL, "rus");

    FILE* a, * b, * c;
    errno_t err;

    err = fopen_s(&a, "A.txt", "r");
    if (err != 0)
    {
        printf("не удалось открыть первый файл");
        return EXIT_FAILURE;
    }
    err = fopen_s(&b, "B.txt", "r");
    if (err != 0)
    {
        printf("не удалось открыть первый файл");
        return EXIT_FAILURE;
    }
    err = fopen_s(&c, "C.txt", "w");
    if (err != 0)
    {
        printf("не удалось открыть первый файл");
        return EXIT_FAILURE;
    }

    int a_size = 0, b_size = 0;

    fscanf_s(a, "%d", &a_size);
    fscanf_s(b, "%d", &b_size);

    if (a_size != b_size)
    {
        printf("размер м-цы одного файл не совместим с вторым");
        return EXIT_FAILURE;
    }

    int** matrix_a = new int* [a_size];
    for (int i = 0; i < a_size; i++)
    {
        matrix_a[i] = new int[a_size];
    }
    int** matrix_b = new int* [a_size];
    for (int i = 0; i < a_size; i++)
    {
        matrix_b[i] = new int[a_size];
    }

    for (int i = 0; i < a_size; i++)
        for (int j = 0; j < a_size; j++)
        {
            fscanf_s(a, "%d", &matrix_a[i][j]);
            fscanf_s(b, "%d", &matrix_b[i][j]);
        }

    //multy
    for (int i = 0; i < a_size; i++)
    {
        for (int j = 0; j < a_size; j++)
        {
            int sum = 0;
            for (int k = 0; k < a_size; k++)
            {
                sum += matrix_a[i][k] * matrix_b[k][j];

            }
            printf("%d ", sum);
            fprintf(c, "%d ", sum);
        }
        printf("\n");
        fprintf(c, "\n");
    }

    return 0;
}