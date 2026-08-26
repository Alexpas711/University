#include <iostream>
using namespace std;

int main()
{
    setlocale(LC_CTYPE, "Russian");
    char fio[] = "Пасевич Алексей Викторович";
    char pas[20], alex[20], vic[20];
    int i = 0, j = 0, k = 0;

    while (fio[i] != ' ') {
        pas[j++] = fio[i++];
    }
    pas[j] = '\0';
    i++;

    j = 0;
    while (fio[i] != ' ') {
        alex[j++] = fio[i++];
    }
    alex[j] = '\0';
    i++;

    j = 0;
    while (fio[i] != '\0') {
        vic[j++] = fio[i++];
    }
    vic[j] = '\0';

    cout << alex << " " << vic << " " << pas;
}

