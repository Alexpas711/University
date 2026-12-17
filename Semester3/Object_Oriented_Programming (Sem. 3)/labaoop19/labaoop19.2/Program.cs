//2.Создайте программу, в которой потоки по очереди выводят сообщения. Используйте lock и очередь для организации.
using System;
using System.CodeDom;
using System.Collections;
using System.Collections.Generic;
using System.Threading;
using static System.Net.Mime.MediaTypeNames;
class Program
{
    static string[] arr = { "string1", "string2", "string3", "string4", "string5", "string6" };
    static Queue<string> lines = new Queue<string>(arr);
    static object locker = new object();
    static int number = 1;
    static void Main(string[] args)
    {
        Thread thread1 = new Thread(PrintQ);
        Thread thread2 = new Thread(PrintQ);
        Thread thread3 = new Thread(PrintQ);
        thread1.Name = "Thread1";
        thread2.Name = "Thread2";
        thread3.Name = "Thread3";
        thread1.Start(1);
        thread2.Start(2);
        thread3.Start(3);
        thread1.Join();
        thread2.Join();
        thread3.Join();
    }
    static void PrintQ(object obj)
    {
        int numbernow = (int)obj;
        while (true)
        {
            lock (locker)
            {
                if (lines.Count == 0)
                {
                    break;
                }
                if(number ==  numbernow)
                {
                    string line = lines.Dequeue();
                    Console.WriteLine(Thread.CurrentThread.Name + ": " + line);
                    number++;
                    if (number > 3)
                    {
                        number = 1;
                    }
                }
            }
            Thread.Sleep(30);
        }
    }
}