using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace labaoop06
{
    public abstract class Device
    {
        public string Producer { get; set; }
        public string Model { get; set; }

        private int _price;
        public int Price
        {
            get 
            {
                return _price; 
            }
            set 
            { 
                if (value < 0)
                {
                    throw new ArgumentException("Цена должна быть положительной");
                }
                _price = value;
            }
        }
        public Device(string producer, string model, int price)
        { 
            Producer = producer;
            Model = model;
            Price = price;
        }
        public abstract int GetWarrantyPeriod();
    }

    public class Smartphone : Device
    {
        public double Inch { get; set; }

        public Smartphone(string producer, string model, int price, double inch) : base (producer, model, price)
        {
            Inch = inch;
        }

        public override int GetWarrantyPeriod()
        {
            return 12;
        }
    }

    public class Laptop : Device
    { 
        public int Ram { get; set; }

        public Laptop(string producer, string model, int price, int ram) : base(producer, model, price)
        {
            Ram = ram;
        }

        public override int GetWarrantyPeriod()
        {
            return 24;
        }
    }

    public class Tablet : Device
    {
        public int Ssd { get; set; }

        public Tablet(string producer, string model, int price, int ssd) : base(producer, model, price)
        {
            Ssd = ssd;
        }

        public override int GetWarrantyPeriod()
        {
            return 18;
        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            Device[] devices = new Device[]
            {
                new Smartphone("Apple", "iPhone 15", 2000, 6),
                new Laptop("Lenovo", "LOQ", 3000, 16),
                new Tablet("Samsung", "A15", 1500, 256)
            };

            foreach (Device device in devices)
            {
                Console.WriteLine($"Устройство: {device.Producer} \"{device.Model}\"");
                Console.WriteLine($"Цена: {device.Price}");
                Console.WriteLine($"Гарантия: {device.GetWarrantyPeriod()} месяцев");
                Console.WriteLine("\n");
            }
            try
            {
                Smartphone mistake = new Smartphone("Apple", "mistake", -100000, 6);
            }
            catch
            {
                Console.WriteLine("Ошибка");
            }
        }
    }
}
