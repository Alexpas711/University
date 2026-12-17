using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace labaoop05
{
    class Product
    {
        public string Name { get; set; }
        protected int Price;

        public Product(string name, int price)
        {
            Name = name;
            Price = price;
        }
        public virtual int GetDiscountedPrice()
        {
            return Price;
        }
        public virtual void DisplayInfo()
        {
            Console.WriteLine($"Товар {Name} стоит {Price}, со скидкой: {GetDiscountedPrice()}");
        }
    }
    class Electronics : Product
    {
        private int number;

        public Electronics(string name, int price,  int number) : base(name, price)
        {
            this.number = number;
        }

        public override int GetDiscountedPrice()
        {
            if (number >= 2)
            {
                return (int)(Price * 0.9);
            }
            return Price;
        }
    }

    class Clothing : Product
    {
        private bool season;

        public Clothing(string name, int price, bool season) : base(name, price)
        {
            this.season = season;
        }

        public override int GetDiscountedPrice()
        {
            if (season)
            {
                return (int)(Price * 0.8);
            }
            return Price;
        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            Product[] products = new Product[]
            {
                new Electronics("Клавиатура", 90, 2),
                new Electronics("Мышка", 30, 1),
                new Clothing("Куртка", 160, true),
                new Clothing("Штаны", 45, false)
            };
            foreach (Product p in products)
            {
                p.DisplayInfo();
            }
        }
    }
}
