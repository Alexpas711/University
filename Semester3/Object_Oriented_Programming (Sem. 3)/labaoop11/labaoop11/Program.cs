using System;

delegate void StringOperation(string text);
class Alarm
{
    public event EventHandler Ring;   

    public void Start()
    {
        Console.WriteLine("Будильник срабатывает!");
        Ring?.Invoke(this, EventArgs.Empty);  
    }
}
class AlarmClock
{
    private string name;
    public AlarmClock(string name)
    {
        this.name = name;
    }
    public void OnRing(object sender, EventArgs e)
    {
        Console.WriteLine($"  {name}: играет");
    }
}
class Program
{
    static void Concat(string text)
    {
        Console.WriteLine("  Конкатенация: " + text + " мир!");
    }
    static void Insert(string text)
    {
        Console.WriteLine("  Вставка:      " + text.Insert(3, "***"));
    }
    static void Remove(string text)
    {
        Console.WriteLine("  Удаление:     " + text.Remove(0, 2));
    }
    static void Main()
    {
        string text = "Привет";
        Console.WriteLine("Исходная строка: " + text);

        StringOperation operations = Concat;   
        operations += Insert;                 
        operations += Remove;                 

        Console.WriteLine("Вызов делегата:");
        operations(text);
        operations -= Insert;                 
        Console.WriteLine("После удаления Insert:");
        operations(text);
        Alarm alarm = new Alarm();

        AlarmClock phone = new AlarmClock("Телефон");
        AlarmClock clock = new AlarmClock("Настольные часы");
        AlarmClock radio = new AlarmClock("Радиобудильник");

        alarm.Ring += phone.OnRing;
        alarm.Ring += clock.OnRing;
        alarm.Ring += radio.OnRing;

        alarm.Start();   

        alarm.Ring -= radio.OnRing;   
        Console.WriteLine("\nРадиобудильник отписан:");
        alarm.Start();   
    }
}