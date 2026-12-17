//1. Создайте атрибут ExportNameAttribute для задания имени экспортируемого метода.
//Напишите метод, который собирает все методы с этим атрибутом и выводит их имена. 
//2.Реализуйте атрибут ExceptionMessageAttribute, который при возникновении исключения в методе выводит заданное сообщение.
using System;
using System.Reflection;

[AttributeUsage(AttributeTargets.Method, AllowMultiple = false)]
public class ExceptionMessageAttribute : Attribute
{
    public string Message { get; }
    public ExceptionMessageAttribute(string message)
    {
        Message = message;
    }
}
[AttributeUsage(AttributeTargets.Method, AllowMultiple = false)]
public class ExportNameAttribute : Attribute
{
    public string Name { get; }
    public ExportNameAttribute(string name)
    {
        Name = name;
    }
}
public class PlusSplit
{
    [ExportName("Сложение")]
    public int Plus(int a, int b)
    {
        return a + b;
    }
    [ExportName("Деление")]
    [ExceptionMessage("Деление на ноль")]
    public double Split(int a, int b)
    {
        return a / b;
    }
}
class Program
{
    static void AttributeMethods(Type type)
    {
        foreach (MethodInfo method in type.GetMethods())
        {
            var attribute = method.GetCustomAttribute<ExportNameAttribute>();
            if (attribute != null)
            {
                Console.WriteLine($"{method.Name} - {attribute.Name}");
            }
        }
    }
    static void Main()
    {
        AttributeMethods(typeof(PlusSplit));
        PlusSplit splitp = new PlusSplit();
        try
        {
            Console.WriteLine(splitp.Split(10, 2));
            Console.WriteLine(splitp.Split(10, 0));
        }
        catch (DivideByZeroException)
        {
            var attribute = typeof(PlusSplit).GetMethod("Split").GetCustomAttribute<ExceptionMessageAttribute>();
            Console.WriteLine(attribute.Message);
        }
    }
}
