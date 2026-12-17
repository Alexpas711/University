#include <iostream>
#include <deque>
#include <queue>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int maxSize;
    cout << "Введите максимальный размер инвентаря: ";
    cin >> maxSize;

    deque<string> inventory;        
    queue<string> waitQueue;    

    int operations;
    cout << "Введите количество операций: ";
    cin >> operations;

    cout << "\nКоманды:\n";
    cout << "1 ADD_NEW <название>     — добавить новый предмет (в конец)\n";
    cout << "2 GET <имя ученика>      — ученик получает предмет (с начала)\n";
    cout << "3 PRINT                  — вывести состояние\n\n";

    for (int i = 0; i < operations; i++) {
        string command;
        cin >> command;

        if (command == "ADD_NEW") {
            string item;
            cin >> item;

            if ((int)inventory.size() < maxSize) {
                inventory.push_back(item);
                cout << "Добавлен новый предмет: " << item << "\n";
            }
            else {
                cout << "Инвентарь заполнен! Предмет '" << item
                    << "' не добавлен.\n";
            }
        }

        else if (command == "GET") {
            string student;
            cin >> student;

            if (!inventory.empty()) {
                string item = inventory.front();
                inventory.pop_front();
                cout << student << " получил предмет: " << item << "\n";
            }
            else {
                cout << "Инвентаря нет! " << student
                    << " добавлен в очередь ожидания.\n";
                waitQueue.push(student);
            }
        }

        else if (command == "PRINT") {
            cout << "\n=== Текущее состояние ===\n";

            cout << "Инвентарь: ";
            if (inventory.empty()) cout << "(пусто)";
            else {
                for (auto& x : inventory) cout << x << " ";
            }
            cout << "\n";

            cout << "Свободных мест: " << (maxSize - inventory.size()) << "\n";

            cout << "Очередь ожидания: ";
            if (waitQueue.empty()) cout << "(нет)";
            else {
                queue<string> temp = waitQueue;
                while (!temp.empty()) {
                    cout << temp.front() << " ";
                    temp.pop();
                }
            }
            cout << "\n=========================\n\n";
        }

        if (!waitQueue.empty() && !inventory.empty()) {
            string student = waitQueue.front();
            string item = inventory.front();
            waitQueue.pop();
            inventory.pop_front();
            cout << "Ожидающий " << student << " получил предмет: " << item << "\n";
        }
    }

    return 0;
}
