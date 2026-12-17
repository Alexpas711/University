#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>

using namespace std;

const int MAX_EXAMS = 10;
const int MAX_STUDENTS = 100;

struct Student {
    char name[50];
    int examCount;
    int grades[MAX_EXAMS];
};

Student students[MAX_STUDENTS];
int studentCount = 0;

bool allGoodGrades(const Student& s) {
    for (int i = 0; i < s.examCount; i++)
        if (s.grades[i] < 4) return false;
    return true;
}

void inputStudent() {
    Student s;
    cout << "ФИО: "; cin.ignore(); cin.getline(s.name, 50);
    cout << "Количество экзаменов: "; cin >> s.examCount;
    for (int i = 0; i < s.examCount; i++) {
        cout << "Оценка " << i + 1 << ": ";
        cin >> s.grades[i];
    }
    students[studentCount++] = s;
}

void printStudent(const Student& s) {
    cout << "ФИО: " << s.name << "\nОценки: ";
    for (int i = 0; i < s.examCount; i++)
        cout << s.grades[i] << " ";
    cout << "\nЕсть ниже 4: " << (allGoodGrades(s) ? "Нет" : "Да") << "\n---\n";
}

void printAll() {
    for (int i = 0; i < studentCount; i++)
        printStudent(students[i]);
}

void calcSuccessRate() {
    int good = 0;
    for (int i = 0; i < studentCount; i++)
        if (allGoodGrades(students[i])) good++;
    if (studentCount == 0) { cout << "Нет студентов.\n"; return; }
    double rate = (double)good / studentCount * 100.0;
    cout << "Успеваемость: " << rate << "%\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    do {
        cout << "\n=== Экзамены ===\n"
            << "1. Добавить студента\n"
            << "2. Показать всех\n"
            << "3. Процент успеваемости\n"
            << "0. Выход\n"
            << "Выбор: ";
        cin >> choice;
        switch (choice) {
        case 1: inputStudent();    break;
        case 2: printAll();        break;
        case 3: calcSuccessRate(); break;
        case 0: break;
        }
    } while (choice != 0);
    return 0;
}