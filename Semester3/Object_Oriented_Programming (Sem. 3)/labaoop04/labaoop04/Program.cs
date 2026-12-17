using System;
using System.Collections.Generic;

namespace ComplexNumbersDemo
{
    public class Complex
    {
        public double Re;
        public double Im;

        public Complex(double re, double im)
        {
            Re = re;
            Im = im;
        }

        //(a+bi) + (c+di) = (a+c) + (b+d)i
        public static Complex operator +(Complex a, Complex b)
        {
            return new Complex(a.Re + b.Re, a.Im + b.Im);
        }

        //(a+bi) - (c+di) = (a-c) + (b-d)i
        public static Complex operator -(Complex a, Complex b)
        {
            return new Complex(a.Re - b.Re, a.Im - b.Im);
        }

        //(a+bi)*(c+di) = (ac-bd) + (ad+bc)i
        public static Complex operator *(Complex a, Complex b)
        {
            double re = a.Re * b.Re - a.Im * b.Im;
            double im = a.Re * b.Im + a.Im * b.Re;
            return new Complex(re, im);
        }

        //(a+bi)/(c+di) = ((ac+bd) + (bc-ad)i) / (c*c+d*d)
        public static Complex operator /(Complex a, Complex b)
        {
            double znam = b.Re * b.Re + b.Im * b.Im;

            if (znam == 0)
            {
                throw new DivideByZeroException("Деление на ноль невозможно.");
            }

            double re = (a.Re * b.Re + a.Im * b.Im) / znam;
            double im = (a.Im * b.Re - a.Re * b.Im) / znam;
            return new Complex(re, im);
        }

        //==
        public static bool operator ==(Complex a, Complex b)
        {
            return a.Re == b.Re && a.Im == b.Im;
        }

        //!=
        public static bool operator !=(Complex a, Complex b)
        {
            return !(a == b);
        }
        public override bool Equals(object obj)
        {
            Complex other = (Complex)obj;
            return this == other;
        }

        public override int GetHashCode()
        {
            return Re.GetHashCode() + Im.GetHashCode();
        }

        public override string ToString()
        {
            if (Im >= 0)
            {
                return Re + " + " + Im + "i";
            }
            else
            {
                return Re + " - " + (-Im) + "i";
            }
        }
    }
    public static class StringListExtensions
    {
        //длина строки
        public static string LongestString(this List<string> list)
        {
            string longest = list[0];

            for (int i = 1; i < list.Count; i++)
            {
                if (list[i].Length > longest.Length)
                {
                    longest = list[i];
                }
            }

            return longest;
        }
        //объединение строк
        public static string Concatenate(this List<string> list)
        {
            string result = "";

            for (int i = 0; i < list.Count; i++)
            {
                result = result + list[i];
            }

            return result;
        }

        //сортировка строк по длине
        public static List<string> SortByLength(this List<string> list)
        {
            List<string> result = new List<string>(list);
            for (int i = 0; i < result.Count - 1; i++)
            {
                for (int j = 0; j < result.Count - 1 - i; j++)
                {
                    if (result[j].Length > result[j + 1].Length)
                    {
                        string temp = result[j];
                        result[j] = result[j + 1];
                        result[j + 1] = temp;
                    }
                }
            }
            return result;
        }
    }
    class Program
    {
        static void Main()
        {
            Console.WriteLine("=== Комплексные числа ===");
            Complex a = new Complex(3, 5);
            Complex b = new Complex(2, -4);
            Console.WriteLine("a = " + a);
            Console.WriteLine("b = " + b);
            Console.WriteLine("a + b = " + (a + b));
            Console.WriteLine("a - b = " + (a - b));
            Console.WriteLine("a * b = " + (a * b));
            Console.WriteLine("a / b = " + (a / b));
            Console.WriteLine("a == b: " + (a == b));
            Console.WriteLine("a != b: " + (a != b));
            Complex c = new Complex(3, 5);
            Console.WriteLine("a == c: " + (a == c));
            Console.WriteLine();
            Console.WriteLine("Методы расширения для List<string>");
            List<string> words = new List<string> { "FIT", "HelloWorld", "lab", "Alex", "I" };
            Console.Write("Список: ");
            PrintList(words);
            Console.WriteLine("Самая длинная строка: " + words.LongestString());
            Console.WriteLine("Объединённая строка: " + words.Concatenate());
            Console.Write("Отсортировано по длине: ");
            PrintList(words.SortByLength());
        }
        static void PrintList(List<string> list)
        {
            string result = "";
            for (int i = 0; i < list.Count; i++)
            {
                result = result + list[i];
                if (i < list.Count - 1)
                {
                    result = result + ", ";
                }
            }
            Console.WriteLine(result);
        }
    }
}