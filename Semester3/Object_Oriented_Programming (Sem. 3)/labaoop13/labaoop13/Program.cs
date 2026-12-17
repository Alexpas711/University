// 1. Создайте List<int> и заполните его числами Фибоначчи (первые 15 чисел).
// Выведите список. Найдите индекс заданного числа. Вставьте новое число в середину списка.
// 2. Создайте Queue<string> для обработки заказов. Добавьте 4 заказа. Обработайте 2 заказа.
// Покажите первый заказ в очереди без удаления.
using System;
using System.Collections.Generic;
class Program
{
    static void Main()
    {
        List<int> numbers = new List<int>();
        int a = 0;
        int b = 1;
        numbers.Add(a);
        numbers.Add(b);
        for (int i = 2; i < 15; i++)
        {
            int next = numbers[i - 2] + numbers[i - 1];
            numbers.Add(next);
        }
        Console.WriteLine(string.Join(", ", numbers));
        Console.Write("Число: ");
        int numberindex = int.Parse(Console.ReadLine());
        int index = -1;
        for (int i = 0; i < numbers.Count; i++)
        {
            if (numbers[i] == numberindex)
            {
                index = i;
                break;
            }
        }
        Console.WriteLine($"{numberindex} - индекс {index}");
        int md = numbers.Count / 2;
        Console.Write("Число: ");
        int numbermd = int.Parse(Console.ReadLine());
        numbers.Insert(md, numbermd);
        Console.WriteLine(string.Join(", ", numbers));

        Queue<string> queues = new Queue<string>();
        queues.Enqueue("Заказ 1");
        queues.Enqueue("Заказ 2");
        queues.Enqueue("Заказ 3");
        queues.Enqueue("Заказ 4");
        Console.WriteLine("Заказы: ");
        foreach (string queue in queues)
        {
            Console.WriteLine(queue);
        }
        Console.WriteLine("Минус 2 заказа: ");
        for (int i = 0; i < 2; i++)
        {
            queues.Dequeue();
        }
        foreach (string queue in queues)
        {
            Console.WriteLine(queue);
        }
        Console.WriteLine($"Первый заказ в очереди: {queues.Peek()}");
    }
}