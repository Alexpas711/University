#include <stdio.h>
#include <iostream>
int main()
{
    setlocale(LC_ALL, "Rus");
    int a; 
    errno_t err;
    FILE* f;
    char str[200];
    char* estr;
    err = fopen_s(&f, "a.txt", "w");
    if (err != 0)
    {
        perror("Невозможно создать файл\n");
        return EXIT_FAILURE; //Завершает программу с кодом ошибки
    }
    for (a = 0; a < 100; a += 3)
    {
        fprintf(f, "%d, ", a);         // записывает a в f
    }
    printf("Данные записаны в файл test.txt\n");
    fclose(f);
    err = fopen_s(&f, "a.txt", "r");   //Открытие для чтения
    if (err != NULL)                   //Проверка открытия файла
    {
        printf("Ошибка открытия файла\n"); return -1;
    }
    else
        printf("\nСчитаны строки:\n");
    estr = fgets(str, sizeof(str), f); //Чтение строки файла      
    if (estr == NULL)                  //Конец файла или ошибка чтения?
        if (feof(f) != 0)
            printf("\nЧтение файла закончено\n");
        else
        {
            printf("\nОшибка чтения из файла\n");
            return -1;
        }
    puts(str);

    return 0;
}
