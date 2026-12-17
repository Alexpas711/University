#include <iostream>
#include <deque>

using namespace std;

int main()
{
    deque <int> c1;

    //Добавляем элементы в deque
    c1.push_back(10);
    c1.push_back(20);
    c1.push_back(30);

    //Выводим размер deque
    cout << "The size of the deque is initially " << c1.size() << endl;
    //Очищаем deque
    c1.clear();

    cout << "The size of the deque after clearing is " << c1.size() << endl;

    return 0;
}
