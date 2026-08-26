#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>

using namespace std;

const int MAX = 100;

struct Sanatorium {
    char name[50];
    char location[50];
    char profile[50];
    int tickets;
};

Sanatorium sanatoriums[MAX];
int sanCount = 0;

void inputSanatorium() {
    if (sanCount >= MAX) { cout << "База полна!\n"; return; }
    Sanatorium s;
    cout << "Название санатория: ";  cin.ignore(); cin.getline(s.name, 50);
    cout << "Место расположения: ";  cin.getline(s.location, 50);
    cout << "Лечебный профиль: ";    cin.getline(s.profile, 50);
    cout << "Количество путевок: ";  cin >> s.tickets;
    sanatoriums[sanCount++] = s;
    cout << "Добавлено.\n";
}

void sortByProfile() {
    for (int i = 0; i < sanCount - 1; i++)
        for (int j = 0; j < sanCount - i - 1; j++)
            if (strcmp(sanatoriums[j].profile, sanatoriums[j + 1].profile) > 0) {
                Sanatorium tmp = sanatoriums[j];
                sanatoriums[j] = sanatoriums[j + 1];
                sanatoriums[j + 1] = tmp;
            }
}

void sortByNameInGroup(int left, int right) {
    for (int i = left; i < right; i++)
        for (int j = left; j < right - (i - left) - 1; j++)
            if (strcmp(sanatoriums[j].name, sanatoriums[j + 1].name) > 0) {
                Sanatorium tmp = sanatoriums[j];
                sanatoriums[j] = sanatoriums[j + 1];
                sanatoriums[j + 1] = tmp;
            }
}

void printTable() {
    if (sanCount == 0) { cout << "База пуста.\n"; return; }

    sortByProfile();

    // сортировка по имени внутри каждой группы профиля
    int i = 0;
    while (i < sanCount) {
        int j = i;
        while (j < sanCount && strcmp(sanatoriums[j].profile, sanatoriums[i].profile) == 0)
            j++;
        sortByNameInGroup(i, j);
        i = j;
    }

    // вывод по группам
    char currentProfile[50] = "";
    for (int k = 0; k < sanCount; k++) {
        if (strcmp(sanatoriums[k].profile, currentProfile) != 0) {
            strcpy(currentProfile, sanatoriums[k].profile);
            cout << "\n=== Профиль: " << currentProfile << " ===\n";
        }
        cout << "  Название: " << sanatoriums[k].name << "\n"
            << "  Расположение: " << sanatoriums[k].location << "\n"
            << "  Путевок: " << sanatoriums[k].tickets << "\n"
            << "  ---\n";
    }
}

void search() {
    char query[50];
    cout << "Поиск по названию/профилю/расположению: ";
    cin.ignore(); cin.getline(query, 50);
    bool found = false;
    for (int i = 0; i < sanCount; i++) {
        if (strstr(sanatoriums[i].name, query) ||
            strstr(sanatoriums[i].profile, query) ||
            strstr(sanatoriums[i].location, query)) {
            cout << "Название: " << sanatoriums[i].name << "\n"
                << "Расположение: " << sanatoriums[i].location << "\n"
                << "Профиль: " << sanatoriums[i].profile << "\n"
                << "Путевок: " << sanatoriums[i].tickets << "\n"
                << "---\n";
            found = true;
        }
    }
    if (!found) cout << "Ничего не найдено.\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    do {
        cout << "\n=== Санатории ===\n"
            << "1. Добавить санаторий\n"
            << "2. Показать таблицу\n"
            << "3. Поиск\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        switch (choice) {
        case 1: inputSanatorium(); break;
        case 2: printTable();      break;
        case 3: search();          break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);
    return 0;
}