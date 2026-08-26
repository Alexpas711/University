#include <iostream>
#include <cstring>
using namespace std;

#define MAX_SIZE 100
#define FILE_NAME "notebook.bin"

struct Contact {
    char fio[60];
    int  birthDay;
    int  birthMonth;
    int  birthYear;
    char address[80];
    char phone[20];
    char workplace[60];
    char position[40];
};

Contact notebook[MAX_SIZE];
int currentSize = 0;

void printContact(const Contact& c, int index) {
    cout << "Запись " << (index + 1) << "\n";
    cout << "  Ф.И.О.             : " << c.fio << "\n";
    cout << "  Дата рождения      : " << c.birthDay << "."
        << c.birthMonth << "." << c.birthYear << "\n";
    cout << "  Адрес              : " << c.address << "\n";
    cout << "  Телефон            : " << c.phone << "\n";
    cout << "  Место работы/учёбы : " << c.workplace << "\n";
    cout << "  Должность          : " << c.position << "\n";
}

void readString(char* buf, int size) {
    char temp[200];
    int i = 0;
    char ch;
    // пропускаем остаток предыдущей строки
    cin.get(ch);
    if (ch != '\n') { buf[i++] = ch; }
    while (i < size - 1) {
        cin.get(ch);
        if (ch == '\n') break;
        buf[i++] = ch;
    }
    buf[i] = '\0';
}

void inputContact() {
    if (currentSize >= MAX_SIZE) {
        cout << "Достигнут максимум записей.\n";
        return;
    }
    Contact& c = notebook[currentSize];

    cout << "Ф.И.О.: ";
    readString(c.fio, 60);

    cout << "День рождения: ";
    cin >> c.birthDay;
    cout << "Месяц рождения (1-12): ";
    cin >> c.birthMonth;
    cout << "Год рождения: ";
    cin >> c.birthYear;

    cout << "Адрес: ";
    readString(c.address, 80);

    cout << "Телефон: ";
    readString(c.phone, 20);

    cout << "Место работы/учёбы: ";
    readString(c.workplace, 60);

    cout << "Должность: ";
    readString(c.position, 40);

    currentSize++;
    cout << "Запись добавлена.\n";
}

void outputAll() {
    if (currentSize == 0) { cout << "Книжка пуста.\n"; return; }
    cout << "\n=== Все записи (" << currentSize << " шт.) ===\n";
    for (int i = 0; i < currentSize; i++)
        printContact(notebook[i], i);
}

void deleteContact() {
    if (currentSize == 0) { cout << "Книжка пуста.\n"; return; }
    outputAll();
    int num;
    cout << "\nНомер записи для удаления (1-" << currentSize << "): ";
    cin >> num;
    if (num < 1 || num > currentSize) { cout << "Неверный номер.\n"; return; }
    for (int i = num - 1; i < currentSize - 1; i++)
        notebook[i] = notebook[i + 1];
    currentSize--;
    cout << "Запись #" << num << " удалена.\n";
}

bool strEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void searchContact() {
    char query[60];
    cout << "\nВведите Ф.И.О. для поиска: ";
    readString(query, 60);
    bool found = false;
    for (int i = 0; i < currentSize; i++) {
        if (strEqual(notebook[i].fio, query)) {
            printContact(notebook[i], i);
            found = true;
        }
    }
    if (!found) cout << "Записи не найдены.\n";
}

void saveToFile() {
    FILE* f;
    fopen_s(&f, FILE_NAME, "wb");
    if (f) {
        fwrite(&currentSize, sizeof(int), 1, f);
        fwrite(notebook, sizeof(Contact), currentSize, f);
        fclose(f);
        cout << "Данные сохранены в \"" << FILE_NAME << "\".\n";
    }
    else {
        cout << "Ошибка открытия файла для записи.\n";
    }
}

void loadFromFile() {
    FILE* f;
    fopen_s(&f, FILE_NAME, "rb");
    if (f) {
        fread(&currentSize, sizeof(int), 1, f);
        fread(notebook, sizeof(Contact), currentSize, f);
        fclose(f);
        cout << "Загружено " << currentSize << " записей.\n";
    }
    else {
        cout << "Ошибка открытия файла.\n";
    }
}

void birthdayGreetings() {
    int day, month;
    cout << "\nВведите сегодняшний день: ";
    cin >> day;
    cout << "Введите сегодняшний месяц: ";
    cin >> month;

    bool anyone = false;
    for (int i = 0; i < currentSize; i++) {
        if (notebook[i].birthDay == day && notebook[i].birthMonth == month) {
            int age = 2025 - notebook[i].birthYear;
            cout << "\n*** Поздравляем с днём рождения! ***\n";
            cout << "    " << notebook[i].fio << "\n";
            cout << "    Исполняется " << age << " лет!\n";
            cout << "    Телефон: " << notebook[i].phone << "\n";
            anyone = true;
        }
    }
    if (!anyone) cout << "Сегодня именинников нет.\n";
}

void showMenu() {
    cout << "1. Добавить запись\n";
    cout << "2. Показать все записи\n";
    cout << "3. Удалить запись\n";
    cout << "4. Поиск по Ф.И.О.\n";
    cout << "5. Сохранить в файл\n";
    cout << "6. Загрузить из файла\n";
    cout << "7. Поздравления с днём рождения\n";
    cout << "0. Выход\n";
    cout << "Выберите пункт: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
        case 1: inputContact();      break;
        case 2: outputAll();         break;
        case 3: deleteContact();     break;
        case 4: searchContact();     break;
        case 5: saveToFile();        break;
        case 6: loadFromFile();      break;
        case 7: birthdayGreetings(); break;
        case 0: cout << "Выход.\n";  break;
        default: cout << "Неверный пункт меню.\n"; break;
        }
    } while (choice != 0);
    return 0;
}