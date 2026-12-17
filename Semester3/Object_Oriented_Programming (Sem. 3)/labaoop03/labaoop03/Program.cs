using System;

class Product
{
    public string Name { get; set; }
    public int Price { get; set; }
    public int Quantity { get; set; }

    public Product(string name, int price)
    {
        this.Name = name;  
        this.Price = price;
        Quantity = 1;
    }

    public int GetTotalValue()
    {
        return Price * Quantity;
    }
    public void Sell(int amount)
    {
        if (Quantity > amount)
        {
            Quantity -= amount;
        }
        else
        {
            Quantity = 0; 
        }
    }
}
namespace labaoop03
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Product product = new Product("Яблоко", 5);

            Console.WriteLine($"Стоимость до продажи: {product.GetTotalValue()}");
            product.Sell(71);
            Console.WriteLine($"Продано 71 шт.");
            Console.WriteLine($"Осталось на складе: {product.Quantity}");
            Console.WriteLine($"Стоимость после продажи: {product.GetTotalValue()}");
        }
    }
}
