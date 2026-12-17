using System;
using System.Globalization;
using System.Text;
using System.Collections.Generic;

namespace FirstAplication
{
    class laboop01
    {
        static void Main(string[] args)
        {
            //1A
            Console.WriteLine("Введите bool: ");
            bool Bool = Convert.ToBoolean(Console.ReadLine());
            Console.WriteLine(Bool);
            Console.WriteLine("Введите byte: ");
            byte Byte = Convert.ToByte(Console.ReadLine());
            Console.WriteLine(Byte);
            Console.WriteLine("Введите sbyte: ");
            sbyte Sbyte = Convert.ToSByte(Console.ReadLine());
            Console.WriteLine(Sbyte);
            Console.WriteLine("Введите char: ");
            char Char = Convert.ToChar(Console.ReadLine());
            Console.WriteLine(Char);
            Console.WriteLine("Введите decimal");
            decimal Decimal = Convert.ToDecimal(Console.ReadLine());
            Console.WriteLine(Decimal);
            Console.WriteLine("Введите Double");
            double Double = Convert.ToDouble(Console.ReadLine());
            Console.WriteLine(Double);
            Console.WriteLine("Введите float");
            float Float = Convert.ToSingle(Console.ReadLine());
            Console.WriteLine(Float);
            Console.WriteLine("Введите int");
            int Int = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine(Int);
            Console.WriteLine("Введите uint");
            uint Uint = Convert.ToUInt32(Console.ReadLine());
            Console.WriteLine(Uint);
            Console.WriteLine("Введите nint");
            nint Nint = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine(Nint);
            Console.WriteLine("Введите nuint");
            nuint Nuint = Convert.ToUInt32(Console.ReadLine());
            Console.WriteLine(Nuint);
            Console.WriteLine("Введите long");
            long Long = Convert.ToInt64(Console.ReadLine());
            Console.WriteLine(Long);
            Console.WriteLine("Введите ulong");
            ulong Ulong = Convert.ToUInt64(Console.ReadLine());
            Console.WriteLine(Ulong);
            Console.WriteLine("Введите short");
            short Short = Convert.ToInt16(Console.ReadLine());
            Console.WriteLine(Short);
            Console.WriteLine("Введите ushort");
            ushort Ushort = Convert.ToUInt16(Console.ReadLine());
            Console.WriteLine(Ushort);
            //1B
            byte a = 100;
            short b = (short)a;

            int c = 257;
            long d = (long)c;

            float e = 1.8f;
            double f = (double)e;

            double g = 3.14;
            decimal h = (decimal)g;

            short i = 45;
            int j = (short)i;

            byte aa = 100;
            short bb = aa;

            int cc = 257;
            long dd = (long)cc;

            float ee = 1.8f;
            double ff = (double)ee;

            double gg = 3.14;
            decimal hh = (decimal)gg;

            short ii = 45;
            int jj = (short)ii;
            //1C
            byte BB1 = 100;
            object obj1 = BB1;
            byte BB2 = (byte)obj1;

            short SS1 = 256;
            object obj2 = SS1;
            short SS2 = (short)obj2;

            int II1 = 1000;
            object obj3 = II1;
            int II2 = (int)obj3;

            long LL1 = 10000;
            object obj4 = LL1;
            long LL2 = (long)obj4;
            //1D
            var age = 5;
            var name = "Alex";

            Console.WriteLine($"Переменная age имеет тип: {age.GetType()}");
            Console.WriteLine($"Переменная name имеет тип: {name.GetType()}");
            //1E
            int? year = null;
            Console.WriteLine($"Количетсво лет: {year}"); // будет пусто 
            //1F
            /*
            var agename = 1;
            agename = "Alex"; // var не может менять тип во время работы
            */
            //2A
            Console.WriteLine("Hello\n");
            Console.WriteLine("book \"The Green mile\"");
            //2B
            string str1 = "Hello World";
            string str2 = "Hello";
            string str3 = "WORLD";

            string s1 = str1 + str2 + str3;
            Console.WriteLine($"1.{s1}");

            string s2 = (string)s1.Clone();
            Console.WriteLine($"2.{s2}");

            string s3 = str1.Substring(6, 5);
            Console.WriteLine($"3.{s3}");

            string[] s4 = str1.Split(' ');
            foreach (string word in s4) Console.WriteLine(word);

            string s5 = str3.Insert(0, "wonderful");
            Console.WriteLine($"5.{s5}");

            string s6 = str1.Remove(6);
            Console.WriteLine($"5.{s6}");
            //интерпретирование использовал в заданиях выше с помощью {};
            //2C
            string STR1 = "";
            Console.WriteLine($"STR1 пустая?: {string.IsNullOrEmpty(STR1)}");

            string STR2 = null;
            Console.WriteLine($"STR2 пустая?: {string.IsNullOrEmpty(STR2)}");

            string STR3 = " ";
            Console.WriteLine($"STR3 пустая, null или из пробелов? {string.IsNullOrWhiteSpace(STR3)}");
            //2D
            StringBuilder SB = new StringBuilder("Hello World!!!");
            Console.WriteLine(SB);
            SB.Remove(0, 5);
            Console.WriteLine(SB);
            SB.Insert(0, "Hi");
            Console.WriteLine(SB);
            SB.Append("???");
            Console.WriteLine(SB);
            //3A
            int[,] matrix =
            {
                { 1, 2, 3 },
                { 4, 5, 6 },
                { 6, 7, 8 }
            };
            for (int m = 0; m < matrix.GetLength(0); m++)
            {
                for (int n = 0; n < matrix.GetLength(1); n++)
                {
                    Console.Write(matrix[m, n] + " ");
                }
                Console.WriteLine();
            }
            //3B
            string[] car = { "opel", "volkswagen", "porsche" };
            for (int k = 0; k < car.Length; k++)
            {
                Console.WriteLine(car[k] + " ");
            }
            Console.WriteLine($"Длина: {car.Length}");
            Console.WriteLine("Введите индекс для замены(0-2): ");
            int index1 = int.Parse(Console.ReadLine());
            Console.WriteLine("Введите элемент, который хотите заменить: ");
            string car2 = Console.ReadLine();
            car[index1] = car2;
            for (int k = 0; k < car.Length; k++)
            {
                Console.WriteLine(car[k] + " ");
            }
            //3C
            int[][] array = new int[3][];
            array[0] = new int[2];
            array[1] = new int[3];
            array[2] = new int[4];
            for (int l = 0; l < array.Length; l++)
            {
                for (int m = 0; m < array[l].Length; m++)
                {
                    Console.Write($"\nВведите значение для ступенчатого массива[{l}][{m}]: ");
                    array[l][m] = int.Parse(Console.ReadLine());
                }
            }
            Console.WriteLine("Ступенчатый массив:");
            for (int l = 0; l < array.Length; l++)
            {
                for (int m = 0; m < array[l].Length; m++)
                {
                    Console.Write(array[l][m] + " ");
                }
                Console.WriteLine();
            }
            //3D
            var String = "Hello, world!";

            var Array = new int[] { 1, 2, 3, 4, 5 };

            Console.WriteLine("Строка: " + String);
            Console.Write("Массив: ");
            for (int l = 0; l < Array.Length; l++)
            {
                Console.Write(Array[l] + " ");
            }
            //4A
            var people = (year: 18, name: "Alex", letter: 'A', car: "no", number: 100L);
            Console.WriteLine($"1.{people.year}; 2.{people.name}; 3.{people.letter}; 4.{people.car}; 5.{people.number}");
            //4B
            var value = (10, "Hello", 'A', "World");
            Console.WriteLine($"Весь кортеж: {value}");
            Console.WriteLine($"Выборочно элементы из кортежа: 1 - {value.Item1}, элемент 3: {value.Item3}, элемент 4: {value.Item4}");
            //4C
            var user = (age: 18, name: "Alex", letter: 'A', car: "no", number: 100L);
            (int userAge, string userName, char _, string _, long _) = user;
            Console.WriteLine($"Способ 1 -> Имя: {userName}, Возраст: {userAge}");
            var (ageage, namename, _, _, _) = user;
            Console.WriteLine($"Способ 2 -> Имя: {namename}, Возраст: {ageage}");
            //4D
            var kkk1 = (10, "Hello", 'A');
            var kkk2 = (10, "Hello", 'A');
            Console.WriteLine($"Сравнение кортежей 1 и 2: {kkk1 == kkk2}");
            //5
            void Function(int[] Numbs, string line)
            {
                int minNum = 9999;
                int maxNum = -9999;
                int Sum = 0;
                for (int i = 0; i < Numbs.Length; i++)
                {
                    if (Numbs[i] < minNum)
                    {
                        minNum = Numbs[i];
                    }
                    if (Numbs[i] > maxNum)
                    {
                        maxNum = Numbs[i];
                    }
                    Sum += Numbs[i];
                }
                char FirstLetter = line[0];
                var Values = (maxNum, minNum, Sum, FirstLetter);
                Console.WriteLine($"Кортеж: {Values}");
            }
            Function(new int[] { 1, 2, 3, 4, 5, 6, 7, 8 }, "Hello World");
            //6
            void checkFunc()
            {
                try
                {
                    checked
                    {
                        int maxInt = int.MaxValue;
                        Console.WriteLine($"Значение от макс + 1: {maxInt + 1}");

                    }
                }
                catch (OverflowException e)
                {
                    Console.WriteLine($"Поймано исключение типа: {e.Message}");
                }
            }
            void uncheckFunc()
            {
                unchecked
                {
                    int maxInt = int.MaxValue;
                    Console.WriteLine($"Значение от макс + 1: {maxInt + 1}");
                }
            }
            checkFunc();
            uncheckFunc();
        }
    }
}