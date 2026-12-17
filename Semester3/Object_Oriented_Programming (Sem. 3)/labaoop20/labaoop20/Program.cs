//1.Создайте массив из 8 миллионов случайных чисел. Используя Parallel.ForEach, найдите все числа,
//которые делятся на 3 и на 5 одновременно. Подсчитайте их количество.
//2. Напишите программу, которая параллельно возводит каждое число массива в куб и сохраняет результат в новый массив. Сравните производительность.

using System;
using System.Diagnostics;
using System.Threading.Tasks;

class Program
{
    static void Main(string[] args)
    {
        int arrsize = 8000000;
        int[] numbers = new int[arrsize];
        Random rand = new Random();
        for (int i = 0; i < arrsize; i++)
        {
            numbers[i] = rand.Next(1, 100);
        }
        int[] numbers35 = new int[arrsize];
        int numbers35count = 0;
        object locker = new object();
        Parallel.ForEach(numbers, number =>
        {
            if (number % 3 == 0 && number % 5 == 0)
            {
                lock (locker)
                {
                    numbers35[numbers35count] = number;
                    numbers35count++;
                }
            }
        });
        Console.WriteLine("Количество найденных чисел: " + numbers35count);
        Console.WriteLine("Первые 10 найденных чисел:");

        for (int i = 0; i < 10; i++)
        {
            Console.Write(numbers35[i] + " ");
        }
        Console.WriteLine();
        int[] cubes = new int[arrsize];
        Stopwatch sw = Stopwatch.StartNew();
        for (int i = 0; i < arrsize; i++)
        {
            cubes[i] = numbers[i] * numbers[i] * numbers[i];
        }
        sw.Stop();
        double time1 = sw.Elapsed.TotalMilliseconds;
        sw.Restart();

        Parallel.For(0, arrsize, i =>
        {
            cubes[i] = numbers[i] * numbers[i] * numbers[i];
        });

        sw.Stop();
        double time2 = sw.Elapsed.TotalMilliseconds;

        Console.WriteLine("Последовательное время: " + time1.ToString("F2") + " мс");

        Console.WriteLine("Параллельное время: " + time2.ToString("F2") + " мс");
        Console.WriteLine("Первые 10 результатов:");
        for (int i = 0; i < 10; i++)
        {
            Console.WriteLine(numbers[i] + " -- " + cubes[i]);
        }
    }
}