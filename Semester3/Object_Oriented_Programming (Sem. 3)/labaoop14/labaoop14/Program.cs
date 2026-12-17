//1.Создайте класс Movie с полями: Title, Genre, Rating, Year. Найдите топ-3 фильма с самым высоким рейтингом в жанре "Комедия". 
//2. Используя ту же коллекцию, определите, все ли фильмы в ней имеют рейтинг выше 5.0, и есть ли хотя бы один фильм, снятый до 1990 года.

using System;
using System.Collections.Generic;
using System.Linq;

public class Movie
{
    public string Title;
    public string Genre;
    public double Rating;
    public int Year;

}
internal class Program
{
    static void Main(string[] args)
    {
        List<Movie> movies = new List<Movie>()
        {
            new Movie { Title = "Одноклассники1", Genre = "Комедия", Rating = 7.0, Year = 2010},
            new Movie { Title = "Одноклассники2", Genre = "Комедия", Rating = 7.5, Year = 2010},
            new Movie { Title = "Одноклассники3", Genre = "Комедия", Rating = 7.8, Year = 2009},
            new Movie { Title = "Одноклассники4", Genre = "Комедия", Rating = 7.9, Year = 2008},
            new Movie { Title = "Одноклассники5", Genre = "Комедия", Rating = 7.1, Year = 2011},
            new Movie { Title = "1 + 1", Genre = "Комедия", Rating = 9.0, Year = 2011},
            new Movie { Title = "Маска", Genre = "Комедия", Rating = 8.5, Year = 1994},
            new Movie { Title = "Один дома", Genre = "Комедия", Rating = 9.5, Year = 1990},
            new Movie { Title = "Темный рыцарь", Genre = "Фантастика", Rating = 8.0, Year = 2008},
            new Movie { Title = "Крёстный отец", Genre = "Драма", Rating = 8.7, Year = 1972},
        };
        var Best333 = (from movie in movies where movie.Title.Contains("Одноклассники") orderby movie.Year descending, movie.Rating descending  select movie);
        foreach(var movie in Best333)
        {
            Console.WriteLine(movie.Title);
        }




























        var Best3 = movies.Where(m => m.Genre == "Комедия").OrderByDescending(m => m.Rating).Take(3);
        foreach (var movie in Best3)
        {
            Console.WriteLine(movie.Title);
        }
        bool Best5 = movies.All(m => m.Rating > 5.0);
        Console.WriteLine($"все фильмы выше 5.0: {Best5}");
        bool old = movies.Any(m => m.Year < 1990);
        Console.WriteLine($"Есть фильмы до 1990: {old}");
    }
}
