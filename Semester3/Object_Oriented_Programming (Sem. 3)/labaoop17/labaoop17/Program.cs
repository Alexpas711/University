//1.Создайте файл с текстом. Напишите программу, которая ищет в файле заданное слово и выводит номера строк, где оно встречается.

using System;
using System.IO;

class Program
{
    static void Main()
    {
        string fileName = "text.txt";
        if (File.Exists(fileName))
        {
            File.Delete(fileName);
        }
        string[] lines = { "string1 apple", "string2 banana", "string3 orange" };
        File.WriteAllLines(fileName, lines);
        Console.Write("Введите слово: ");
        string word = Console.ReadLine();
        string[] linesfile = File.ReadAllLines(fileName);
        int number = 1;
        bool found = false;
        foreach (string line in linesfile) 
        {
            if(line.Contains(word))
            {
                Console.WriteLine($"Слово {word} встркчается в строке {number}");
                found = true;
            }
            number++;
        }
        if(!found)
        {
            Console.WriteLine("Слово не найдено");
        }
    }
}