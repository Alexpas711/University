using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace labaoop08
{
    public struct StudentGrade
    {
        public string Subject;
        public int Score;
        public DateTime Date;
        public StudentGrade(string subject, int score, DateTime date)
        {
            Subject = subject;
            Score = score;
            Date = date;
        }
        public void Display()
        {
            Console.WriteLine($"Предмет: {Subject}; Оценка: {Score}; Дата: {Date:dd.MM.yyyy}");
        }

        public static double AverageGarde(StudentGrade[] grades)
        {
            if (grades == null || grades.Length == 0) return 0;
            double sum = 0;
            foreach (var g in grades)
            {
                sum += g.Score;
            }
            return sum / grades.Length;
        }

        public static StudentGrade BestGrade(StudentGrade[] grades) 
        {
            StudentGrade best = grades[0];
            foreach (var g in grades)
            {
                if (g.Score > best.Score)
                {
                    best = g;
                }
            }
            return best;
        }
        public static StudentGrade WorstGrade(StudentGrade[] grades)
        { 
            StudentGrade worst = grades[0];
            foreach (var g in grades)
            {
                if (g.Score < worst.Score)
                {
                    worst = g;
                }
            }
            return worst;
        }
    }

    public enum FuelType
    {
        Petrol = 2,
        Diesel = 3,
        Gas = 1,
        Electric = 4
    }
    internal class Program
    {
        public static double Price(FuelType fuel)
        {
            int priceunit = (int)fuel;
            int volume = (fuel == FuelType.Electric) ? 100 : 50;
            return priceunit * volume;
        }

        static void Main(string[] args)
        {
            StudentGrade[] grades = new StudentGrade[]
            {
            new StudentGrade("Математика", 5, new DateTime(2025, 5, 20)),
            new StudentGrade("Физика", 3, new DateTime(2025, 5, 22)),
            new StudentGrade("Информатика", 4, new DateTime(2025, 5, 25))
            };

            Console.WriteLine("Все оценки:");
            foreach (StudentGrade g in grades)
            {
                g.Display();
            }

            Console.WriteLine();
            Console.WriteLine($"Средний балл: {StudentGrade.AverageGarde(grades):F2}");

            Console.Write("Лучшая оценка: ");
            StudentGrade.BestGrade(grades).Display();

            Console.Write("Худшая оценка: ");
            StudentGrade.WorstGrade(grades).Display();

            Console.WriteLine();
            Console.WriteLine("Стоимость топлива:");
            Console.WriteLine($"Petrol:   {Price(FuelType.Petrol)}");
            Console.WriteLine($"Diesel:   {Price(FuelType.Diesel)}");
            Console.WriteLine($"Gas:      {Price(FuelType.Gas)}");
            Console.WriteLine($"Electric: {Price(FuelType.Electric)}");
        }
    }
}
