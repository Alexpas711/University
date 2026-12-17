// 1. Дан массив строк. Используя лямбда-выражение с Array.FindAll, найдите все строки, которые не содержат пробелов.
// Используя Array.ConvertAll, добавьте к каждой строке её длину в скобках. Выведите результаты.
// 2. Создайте Func<string, int> для подсчета количества гласных букв в строке. Используйте её для обработки каждой строки.
using System;
internal class Program
{
    static void Main(string[] args)
    {
        string[] strings = { "oop", "asd asd", "syap", "kpo", "ksis"};
        Console.WriteLine("Исходный массив: " + string.Join(", ", strings));
        Console.WriteLine();
        string[] clearstrings1 = Array.FindAll(strings, stringnumber => !stringnumber.Contains(" "));
        Console.WriteLine("Все строки, которые не содержат пробелов: " + string.Join(", ", clearstrings1));
        string[] sizestrings = Array.ConvertAll(strings, stringnumber => stringnumber + "(" + $"{stringnumber.Length}" + ")");
        Console.WriteLine("Все строки + (длина строки): " + string.Join(", ", sizestrings));

        Func<string, int> clearstrings2 = s =>
        {
            int number = 0;
            foreach (char c in s) 
            { 
                if("aeioyu".Contains(c.ToString()))
                {
                    number++;
                }
            }
            return number;
        };
        for (int i = 0; i < strings.Length; i++) 
        {
            int result = clearstrings2(strings[i]);
            Console.WriteLine($"{strings[i]}: {result}");    
        }
    }
}
