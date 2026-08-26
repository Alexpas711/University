#include <iostream>
#include <deque>

using namespace std;

int main()
{
    deque <int> c1;

    //Заполняем deque значениями
    c1.push_back(10);
    c1.push_back(20);

    //Получаем ссылки на элементы
    const int& i = c1.at(0); //Первый элемент
    int& j = c1.at(1);

    //Выводим значения элементов
    cout << "The first element is " << i << endl;
    cout << "The second element is " << j << endl;

    //Изменяем второй элемент 
    j = 21;
    cout << "Updated second element is " << j << endl;

    //Добавляем новый элемент
    c1.push_back(30);

    //Выводим все элементы контейнера
    cout << "Elemets in c1: ";
    for (int value : c1)
        cout << value << " ";
    cout << endl;
    return 0;
}
