//1.Создайте программу с массивом чисел. Запустите несколько потоков, каждый из которых вычисляет сумму своей части массива.
//Главный поток суммирует результаты.
using System;
using System.Threading;

class Program
{
    static int[] arr = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    static int sum1 = 0;
    static int sum2 = 0;
    static int sum3 = 0;
    static void Main(string[] args)
    {
        Console.WriteLine("Главный поток id: " + Thread.CurrentThread.ManagedThreadId + " запущен");
        Thread thread1 = new Thread(SUM1);
        Thread thread2 = new Thread(SUM2);
        Thread thread3 = new Thread(SUM3);
        thread1.Start();
        thread2.Start();
        thread3.Start();
        thread1.Join();
        thread2.Join();
        thread3.Join();
        int totalSum = sum1 + sum2 + sum3;
        Console.WriteLine("Главный поток id: " + Thread.CurrentThread.ManagedThreadId + ", сумма: " + totalSum);
    }
    static void SUM1()
    {
        for (int i = 0; i < 3; i++)
        {
            sum1 += arr[i];
        }
        Console.WriteLine("Поток 1 id: " + Thread.CurrentThread.ManagedThreadId + ", сумма: " + sum1);
    }
    static void SUM2()
    {
        for (int i = 3; i < 6; i++)
        {
            sum2 += arr[i];
        }
        Console.WriteLine("Поток 2 id: " + Thread.CurrentThread.ManagedThreadId + ", сумма: " + sum2);
    }
    static void SUM3()
    {
        for (int i = 6; i < 9; i++)
        {
            sum3 += arr[i];
        }
        Console.WriteLine("Поток 3 id: " + Thread.CurrentThread.ManagedThreadId + ", сумма: " + sum3);
    }
}