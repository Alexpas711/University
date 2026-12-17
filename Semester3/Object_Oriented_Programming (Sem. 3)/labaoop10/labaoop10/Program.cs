//1. Создайте обобщенный интерфейс ISortableCollection<T> с операциями: Add(T item), RemoveAt(int index), Sort(), GetSorted(), Get(int index)
//2.Реализуйте обобщенный класс SortableCollection<T> где T : IComparable<T>, который наследует интерфейс ISortableCollection<T>. Внутри используйте массив для хранения элементов. Реализуйте методы интерфейса с обработкой исключений (выход за границы, пустая коллекция) и блоком finally для логирования. Добавьте пузырьковую сортировку. Проверьте работу с типами int, double, string.

using System;
namespace labaoop10
{
    interface ISortableCollection<T>
    {
        void Add(T item);
        void RemoveAt(int index);
        void Sort();
        T[] GetSorted();
        T Get(int index);
    }
    class SortableCollection<T> : ISortableCollection<T> where T : IComparable<T>
    {
        private T[] items = new T[4];
        private int count = 0;
        public void Add(T item)
        {
            try
            {
                if (count == items.Length)
                {
                    T[] big = new T[items.Length * 2];
                    for (int i = 0; i < items.Length; i++)
                    {
                        big[i] = items[i];
                    }
                    items = big;
                }
                items[count] = item;
                count++;
            }
            finally 
            {
                Console.WriteLine("Add выполнен");
            }
        }
        public void RemoveAt(int index)
        {
            try
            {
                CheckIndex(index);
                for (int i = index; i < count - 1; i++)
                {
                    items[i] = items[i + 1];
                }
                count--;
            }
            finally
            {
                Console.WriteLine("RemoveAt выполнен");
            }
        }

        public T Get(int index)
        {
            try
            {
                CheckIndex(index);
                return items[index];
            }
            finally
            {
                Console.WriteLine("Get выполнен");
            }
        }

        public void Sort()
        {
            try
            {
                for (int i = 0; i < count - 1; i++)
                {
                    for (int j = 0; j < count - 1 - i; j++)
                    {
                        if (items[j].CompareTo(items[j + 1]) > 0)
                        {
                            T temp = items[j];
                            items[j] = items[j + 1];
                            items[j + 1] = temp;
                        }
                    }
                }
            }
            finally
            { 
                Console.WriteLine("Sort выполнен"); 
            }
        }

        public T[] GetSorted()
        {
            try
            {
                if (count == 0)
                {
                    throw new InvalidOperationException("Коллекция пуста");
                }
                T[] copy = new T[count];
                for (int i = 0; i < count; i++)
                {
                    copy[i] = items[i];
                }

                for (int i = 0; i < count - 1; i++)
                {
                    for (int j = 0; j < count - 1 - i; j++)
                    {
                        if (copy[j].CompareTo(copy[j + 1]) > 0)
                        {
                            T temp = copy[j];
                            copy[j] = copy[j + 1];
                            copy[j + 1] = temp;
                        }
                    }
                }
                return copy;
            }
            finally
            {
                Console.WriteLine("GetSorted выполнен");
            }
        }
        private void CheckIndex(int index) 
        { 
            if(count == 0)
            {
                throw new InvalidOperationException("Коллекция пустая");
            }
            if(index < 0 || index >= count)
            {
                throw new ArgumentOutOfRangeException("index", "Выход за границы");
            } 
        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            var ints = new SortableCollection<int>();
            ints.Add(5);
            ints.Add(2);
            ints.Add(9);
            ints.Add(1);
            ints.Add(7);  
            ints.Sort();
            Console.WriteLine("int: " + ints.Get(0) + " " + ints.Get(1) + " " + ints.Get(2) + " " + ints.Get(3) + " " + ints.Get(4));

            var doubles = new SortableCollection<double>();
            doubles.Add(3.5);
            doubles.Add(1.2);
            doubles.Add(2.8);
            Console.Write("double: ");
            foreach (double d in doubles.GetSorted())
            {
                Console.Write(d + " ");
            }
            Console.WriteLine();

            var strings = new SortableCollection<string>();
            strings.Add("banana");
            strings.Add("apple");
            strings.Add("cherry");
            strings.Sort();
            Console.WriteLine("string: " + strings.Get(0) + " " + strings.Get(1) + " " + strings.Get(2));

            ints.RemoveAt(0);

            try
            {
                ints.Get(10);
            }
            catch (ArgumentOutOfRangeException ex)
            {
                Console.WriteLine("Ошибка: " + ex.Message);
            }

            try
            {
                var empty = new SortableCollection<int>();
                empty.RemoveAt(0);
            }
            catch (InvalidOperationException ex)
            {
                Console.WriteLine("Ошибка: " + ex.Message);
            }
        }
    }
}