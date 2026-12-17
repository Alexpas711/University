using System;
using System.Collections.Generic;
using System.Linq;
using System.Linq.Expressions;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading.Tasks;

namespace labaoop09
{
    class NegativeDiscriminantException : Exception
    {
        public NegativeDiscriminantException() : base() { }
        public NegativeDiscriminantException(string message) : base(message) { }
        public NegativeDiscriminantException(string message, Exception inner) : base(message, inner) { }
        public decimal Discriminant { get; set; }
    }

    class QuadraticEquation
    {
        public double A { get; set; }
        public double B { get; set; }
        public double C { get; set; }

        public QuadraticEquation(double a, double b, double c)
        {
            A = a;
            B = b;
            C = c;
        }
        public void Solve()
        {
            double D = B * B - 4 * A * C;
            if (D < 0)
            {
                NegativeDiscriminantException ex = new NegativeDiscriminantException($"Дискриминант должен быть положительным {D}");
                ex.Discriminant = (decimal)D;
                throw ex;
            }
            double X1 = (-B + Math.Sqrt(D)) / (2 * A);
            double X2 = (-B - Math.Sqrt(D)) / (2 * A);
            Console.WriteLine($"X1 = {X1}");
            Console.WriteLine($"X2 = {X2}");

        }
    }
    class InvalidRatingException : Exception 
    { 
        public InvalidRatingException() : base() { }
        public InvalidRatingException(string message) : base(message) { }
        public InvalidRatingException(string message, Exception inner) : base(message, inner) { }
        public decimal InputError {  get; set; }
    }

    class Rating
    {
        public int Score { get; set; }
        public Rating(int score) { Score = score; }
        public void SetRating(int score)
        {
            if (score < 0 || score > 5)
            {
                InvalidRatingException ex = new InvalidRatingException("Ошибка ввода");
                ex.InputError = (decimal)score;
                throw ex;
            }
            Console.WriteLine($"Оценка = {score}");
        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            QuadraticEquation quadraticEquation = new QuadraticEquation(1, 2, 3);
            try
            {
                quadraticEquation.Solve();
            }
            catch (NegativeDiscriminantException ex)
            {
                Console.WriteLine(ex.Message);
                Console.WriteLine(ex.Discriminant);
            }
            try
            {
                Rating rating = new Rating(0);
                rating.SetRating(6);
            }
            catch (InvalidRatingException ex)
            {
                Console.WriteLine(ex.Message);
                Console.WriteLine(ex.InputError);
            }

        }
    }
}
