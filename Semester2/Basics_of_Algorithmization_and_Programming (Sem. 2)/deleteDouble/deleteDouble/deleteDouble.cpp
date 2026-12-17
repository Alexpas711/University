#include <iostream>
using namespace std;
//Структура узла
struct Node {
    int data;           //данные
    Node* next = nullptr; //указатель на следующий элемент
    Node* prev = nullptr; //указатель на предыдущий элемент
};
void deleteDouble(Node* head) { //функция удаления дубликатов
    if (head == nullptr) return;
    Node* current = head;
    while (current != nullptr) { //берем каждый элемент списка по очереди
        Node* runner = current->next; //начинаем проверку со следующего элемента
        while (runner != nullptr) {  //ищем дубликаты до конца списка
            if (runner->data == current->data) {
                Node* duplicate = runner; //Если нашли дубликат, запоминаем его, чтобы удалить
                runner = runner->next;  //сдвигаем указатель runner вперед, чтобы не потерять связь с остатком списка
                if (duplicate->next != nullptr) { //перестраиваем связи в списке в обход удаляемого узла
                    duplicate->next->prev = duplicate->prev;
                }
                if (duplicate->prev != nullptr) {
                    duplicate->prev->next = duplicate->next;
                }
                delete duplicate;      //освобождаем память
            }
            else {
                runner = runner->next; //если элемент не дубликат, просто идем дальше
            }
        }
        current = current->next; //переходим к следующему элементу
    }
}
void printList(Node* head) { //функция для вывода списка на экран
    while (head != nullptr) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << std::endl;
}
void append(Node*& head, int data) { //функция для добавления элемента в конец списка
    Node* newNode = new Node{ data };
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
}
int main() {
    setlocale(LC_CTYPE, "Rus");
    Node* head = nullptr;
    //создаем список
    append(head, 1);
    append(head, 2);
    append(head, 3);
    append(head, 2);
    append(head, 4);
    append(head, 1);
    append(head, 5);
    cout << "Исходный список: ";
    printList(head);
    deleteDouble(head);  //удаляем дубликаты
    cout << "Список после удаления повторений: ";
    printList(head);
    while (head != nullptr) { //очистка памяти 
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}