#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>

using namespace std;

struct Train {
    char destination[50];
    int number;
    int hours;
    int minutes;
};

const int TRAIN_COUNT = 8;
Train trains[TRAIN_COUNT];

void inputTrains() {
    cout << "Введите данные о " << TRAIN_COUNT << " поездах:\n";
    for (int i = 0; i < TRAIN_COUNT; i++) {
        cout << "\nПоезд " << i + 1 << ":\n";
        cout << "Пункт назначения: "; cin.ignore(); cin.getline(trains[i].destination, 50);
        cout << "Номер поезда: ";     cin >> trains[i].number;
        cout << "Время отправления (часы минуты): ";
        cin >> trains[i].hours >> trains[i].minutes;
    }
}

void sortByDestination() {
    for (int i = 0; i < TRAIN_COUNT - 1; i++)
        for (int j = 0; j < TRAIN_COUNT - i - 1; j++)
            if (strcmp(trains[j].destination, trains[j + 1].destination) > 0) {
                Train tmp = trains[j];
                trains[j] = trains[j + 1];
                trains[j + 1] = tmp;
            }
}

void printTrain(const Train& t) {
    cout << "Пункт назначения: " << t.destination << "\n"
        << "Номер поезда: " << t.number << "\n"
        << "Время отправления: "
        << (t.hours < 10 ? "0" : "") << t.hours << ":"
        << (t.minutes < 10 ? "0" : "") << t.minutes << "\n"
        << "---\n";
}

void printAll() {
    for (int i = 0; i < TRAIN_COUNT; i++)
        printTrain(trains[i]);
}

void searchAfterTime() {
    int h, m;
    cout << "Введите время (часы минуты): "; cin >> h >> m;
    int inputTime = h * 60 + m;
    bool found = false;
    for (int i = 0; i < TRAIN_COUNT; i++) {
        int trainTime = trains[i].hours * 60 + trains[i].minutes;
        if (trainTime > inputTime) {
            printTrain(trains[i]);
            found = true;
        }
    }
    if (!found) cout << "Поездов после указанного времени нет.\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    inputTrains();
    sortByDestination();

    cout << "\n=== Поезда (отсортированы по пункту назначения) ===\n";
    printAll();

    cout << "\n=== Поиск поездов после указанного времени ===\n";
    searchAfterTime();

    return 0;
}