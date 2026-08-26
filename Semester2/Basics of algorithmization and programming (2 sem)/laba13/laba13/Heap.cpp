#include "Heap.h"
#include <iostream>
#include <iomanip>
void AAA::print()
{
	std::cout << x;
}
namespace heap
{
	Heap* create(int maxsize, CMP(*f)(void*, void*)) {
		return new Heap(maxsize, f);
	}
	int Heap::left(int ix)//Если индекс выходит за пределы — возвращает -1.
	{
		return (2 * ix + 1 >= size) ? -1 : (2 * ix + 1);
	}
	int Heap::right(int ix)
	{
		return (2 * ix + 2 >= size) ? -1 : (2 * ix + 2);
	}
	//Родитель
	int Heap::parent(int ix)
	{
		return (ix + 1) / 2 - 1;
	}
	//Меняет два указателя местами
	void Heap::swap(int i, int j)
	{
		void* buf = storage[i];
		storage[i] = storage[j];
		storage[j] = buf;
	}
	//Алгоритм:
	//Находим левого и правого ребёнка.
		//Выбираем большего.
		//Если ребёнок больше родителя — меняем.
		//Рекурсивно продолжаем.
	void Heap::heapify(int ix)
	{
		int l = left(ix), r = right(ix), irl = ix;
		if (l > 0)
		{
			if (isGreat(storage[l], storage[ix])) irl = l;
			if (r > 0 && isGreat(storage[r], storage[irl])) 	irl = r;
			if (irl != ix)
			{
				swap(ix, irl);
				heapify(irl);
			}
		}
	}
    //insert — вставка
	void Heap::insert(void* x)
	{
		int i;
		if (!isFull())
		{
			storage[i = ++size - 1] = x;
			while (i > 0 && isLess(storage[parent(i)], storage[i]))
			{
				swap(parent(i), i);
				i = parent(i);
			}
		}
	}
	//Алгоритм:
//Сохраняем корень.
//Переносим последний элемент в корень.
//Уменьшаем size.
//Просеиваем вниз.
	void* Heap::extractMax()
	{
		void* rc = nullptr;
		if (!isEmpty())
		{
			rc = storage[0];
			storage[0] = storage[size - 1];
			size--;
			heapify(0);
		} return rc;
	}
	// Удалить и вернуть минимальный элемент max-кучи.
// Минимум гарантированно находится среди листьев
// (индексы от size/2 до size-1).
	void* Heap::extractMin() {
		if (isEmpty()) return nullptr;  // Куча пуста — возвращаем nullptr

		// Ищем индекс минимального элемента среди листьев
		int minIdx = size / 2;          // Первый лист
		for (int i = minIdx + 1; i < size; i++) {
			if (isLess(storage[i], storage[minIdx]))
				minIdx = i;             // Обновляем индекс минимума
		}

		// Удаляем найденный элемент по индексу
		return extractI(minIdx);
	}
	// Удалить и вернуть элемент с индексом i.
	// Работает для любого допустимого индекса 0 <= i < size.
	void* Heap::extractI(int i) {
		if (isEmpty() || i < 0 || i >= size)
			return nullptr;             // Некорректный индекс — возвращаем nullptr

		void* removed = storage[i];    // Сохраняем удаляемый элемент

		// Заменяем удаляемый элемент последним элементом кучи
		storage[i] = storage[size - 1];
		size--;                        // Уменьшаем размер кучи

		if (i >= size) return removed; // Удалили последний — восстанавливать не нужно

		// Восстанавливаем свойство кучи: сначала пробуем sift-up
		while (i > 0 && isLess(storage[parent(i)], storage[i])) {
			swap(parent(i), i);        // Поднимаем вверх, если нарушен порядок
			i = parent(i);
		}

		// Затем применяем heapify вниз на случай, если новый элемент меньше потомков
		heapify(i);

		return removed;                // Возвращаем удалённый элемент
	}
	// Объединить текущую кучу с кучей other.
	// Все элементы other вставляются в текущую кучу.
	// После объединения other не изменяется.
	void Heap::unionHeap(Heap& other) {
		// Вставляем каждый элемент второй кучи в текущую
		for (int i = 0; i < other.size; i++) {
			if (isFull()) break;       // Останавливаемся, если текущая куча заполнена
			insert(other.storage[i]);  // insert восстанавливает свойство кучи (sift-up)
		}
	}

	//scan — вывод кучи
	void Heap::scan(int i) const     //Вывод значений элементов на экран
	{
		int probel = 20;
		std::cout << '\n';
		if (size == 0)
			std::cout << "Куча пуста";
		for (int u = 0, y = 0; u < size; u++)
		{
			std::cout << std::setw(probel + 10) << std::setfill(' ');
			((AAA*)storage[u])->print();
			if (u == y)
			{
				std::cout << '\n';
				if (y == 0)
					y = 2;
				else
					y += y * 2;
			}
			probel /= 2;
		}
		std::cout << '\n';
	}
}
