//1. Спроектируйте систему "Кинотеатр". Классы: Movie, Hall, Session, Ticket, Viewer. Постройте диаграмму классов.
//2. Реализуйте код. Добавьте методы для выбора сеанса и покупки билетов.
//3. Постройте диаграмму последовательности для сценария "Зритель покупает билет на сеанс".
//Покажите взаимодействие между объектами: зритель, касса, сеанс, билет.

using System;
using System.Collections.Generic;
public class Movie
{
    public string Title { get; }
    public int Duration { get; }   
    public int AgeLimit { get; }   
    public Movie(string title, int duration, int ageLimit)
    {
        Title = title;
        Duration = duration;
        AgeLimit = ageLimit;
    }
    public string GetInfo()
    {
        return $"{Title}, {Duration} мин, {AgeLimit}+";
    }
}
public class Hall
{
    public int Number { get; }
    public int Rows { get; }
    public int SeatsInRow { get; }
    public Hall(int number, int rows, int seatsInRow)
    {
        Number = number;
        Rows = rows;
        SeatsInRow = seatsInRow;
    }
    public int GetCapacity()
    {
        return Rows * SeatsInRow;
    }
}
public class Session
{
    public Movie Movie { get; }
    public Hall Hall { get; }
    public string Time { get; }
    public double Price { get; }
    private List<Ticket> _tickets;
    public Session(Movie movie, Hall hall, string time, double price)
    {
        Movie = movie;
        Hall = hall;
        Time = time;
        Price = price;
        _tickets = new List<Ticket>();
    }
    public bool IsSeatFree(int row, int seat)
    {
        if (row < 1 || row > Hall.Rows || seat < 1 || seat > Hall.SeatsInRow)
        {
            return false;
        }
        foreach (Ticket ticket in _tickets)
        {
            if (ticket.Row == row && ticket.Seat == seat)
            {
                return false;
            }
        }
        return true;
    }
    public void AddTicket(Ticket ticket)
    {
        _tickets.Add(ticket);
    }
    public int GetFreeSeats()
    {
        return Hall.GetCapacity() - _tickets.Count;
    }
    public string GetInfo()
    {
        return $"{Time}, {Movie.GetInfo()}, зал {Hall.Number}, {Price} руб., свободно мест: {GetFreeSeats()}";
    }
}
public class Ticket
{
    public Session Session { get; }
    public Viewer Viewer { get; }
    public int Row { get; }
    public int Seat { get; }
    public Ticket(Session session, Viewer viewer, int row, int seat)
    {
        Session = session;
        Viewer = viewer;
        Row = row;
        Seat = seat;
    }
    public string GetInfo()
    {
        return $"{Session.Movie.Title}, {Session.Time}, зал {Session.Hall.Number}, ряд {Row}, место {Seat}";
    }
}
public class Viewer
{
    public string Name { get; }
    public int Age { get; }

    private List<Ticket> _tickets;
    public Viewer(string name, int age)
    {
        Name = name;
        Age = age;
        _tickets = new List<Ticket>();
    }
    public void AddTicket(Ticket ticket)
    {
        _tickets.Add(ticket);
    }
    public void ShowTickets()
    {
        Console.WriteLine($"Билеты зрителя {Name}:");
        if (_tickets.Count == 0)
        {
            Console.WriteLine("  Билетов нет");
            return;
        }
        foreach (Ticket ticket in _tickets)
        {
            Console.WriteLine($"  {ticket.GetInfo()}");
        }
    }
}
public class BoxOffice
{
    private List<Session> _sessions;
    public BoxOffice()
    {
        _sessions = new List<Session>();
    }
    public void AddSession(Session session)
    {
        _sessions.Add(session);
    }
    public void ShowSessions()
    {
        Console.WriteLine("Афиша сеансов:");
        for (int i = 0; i < _sessions.Count; i++)
        {
            Console.WriteLine($"  {i + 1} {_sessions[i].GetInfo()}");
        }
    }
    public Session ChooseSession(int number)
    {
        if (number < 1 || number > _sessions.Count)
        {
            Console.WriteLine($"Сеанс {number} не найден");
            return null;
        }
        return _sessions[number - 1];
    }
    public Ticket SellTicket(Session session, Viewer viewer, int row, int seat)
    {
        if (!session.IsSeatFree(row, seat))
        {
            Console.WriteLine($"Место (ряд {row}, место {seat}) занято или не существует");
            return null;
        }
        Ticket ticket = new Ticket(session, viewer, row, seat);
        session.AddTicket(ticket);
        viewer.AddTicket(ticket);
        Console.WriteLine($"Билет продан: {viewer.Name}, ряд {row}, место {seat}");
        return ticket;
    }
}

class Program
{
    static void Main()
    {
        Movie movie1 = new Movie("Интерстеллар", 169, 12);
        Movie movie2 = new Movie("Шрек", 90, 0);
        Hall hall1 = new Hall(1, 5, 10);
        Hall hall2 = new Hall(2, 4, 8);
        BoxOffice boxOffice = new BoxOffice();
        boxOffice.AddSession(new Session(movie1, hall1, "18:00", 450));
        boxOffice.AddSession(new Session(movie2, hall2, "20:30", 350));
        Viewer viewer1 = new Viewer("Зритель1", 25);
        Viewer viewer2 = new Viewer("Зритель2", 22);
        boxOffice.ShowSessions();
        Session session = boxOffice.ChooseSession(1);
        if (session != null)
        {
            boxOffice.SellTicket(session, viewer1, 3, 5);
        }
        session = boxOffice.ChooseSession(1);
        if (session != null)
        {
            boxOffice.SellTicket(session, viewer2, 3, 5);
        }
        boxOffice.SellTicket(session, viewer2, 3, 6);
        boxOffice.ChooseSession(5);
        Console.WriteLine();
        boxOffice.ShowSessions();
        Console.WriteLine();
        viewer1.ShowTickets();
        viewer2.ShowTickets();
    }
}
