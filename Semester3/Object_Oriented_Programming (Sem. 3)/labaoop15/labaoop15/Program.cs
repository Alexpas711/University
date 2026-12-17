//1.Создайте класс Point с полями x и y. Добавьте метод DistanceTo(),
//принимающий другую точку. Используя рефлексию, выведите информацию о параметрах этого метода.
//2. Получите информацию о сборке и выведите все структуры, объявленные в ней.
using System;
using System.Reflection;
class Point
{
    public int x;
    public int y;

    public Point(int x, int y)
    {
        this.x = x;
        this.y = y;
    }
    public double DistanceTo(Point point2)
    {
        double dx = x - point2.x;
        double dy = y - point2.y;
        return Math.Sqrt(dx * dx + dy * dy);
    }
}
class Program
{
    static void Main()
    {
        Type type = typeof(Point);
        MethodInfo methodInfo = type.GetMethod("DistanceTo");
        ParameterInfo[] parameters = methodInfo.GetParameters();
        Console.WriteLine($"метод {methodInfo.Name}");
        Console.WriteLine($"возвращаемый тип {methodInfo.ReturnType.Name}");
        Console.WriteLine($"количество параметров {parameters.Length}");

        foreach (ParameterInfo param in parameters)
        {
            Console.WriteLine($"имя {param.Name}");
            Console.WriteLine($"тип {param.ParameterType.Name}");
            Console.WriteLine($"место {param.Position}");
            Console.WriteLine($"количество параметров {param.IsOptional}");
        }
        Assembly asm = Assembly.GetExecutingAssembly();
        Console.WriteLine($"\nСборка: {asm.FullName}");
        Console.WriteLine("Структуры в сборке:");
        foreach (Type t in asm.GetTypes())
        {
                Console.WriteLine($"  {t.Name}");  
        }
    }
}
