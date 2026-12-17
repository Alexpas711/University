//2. Напишите программу, которая создает резервную копию всех файлов из указанной папки (копирует их в папку Backup).

using System;
using System.IO;

class Program
{
    static void Main()
    {
        string file = "files";
        string backup = "Backup";
        if (!Directory.Exists(file)) 
        { 
            Directory.CreateDirectory(file);
            File.WriteAllText(Path.Combine(file, "text1.txt"), "string1");
            File.WriteAllText(Path.Combine(file, "text2.txt"), "string2");
        }
        Directory.CreateDirectory(backup);
        foreach(string file1 in Directory.GetFiles(file))
        {
            string filename = Path.GetFileName(file1);
            File.Copy(file1, Path.Combine(backup, filename));
            Console.WriteLine($"Скопирован {filename}");
        }
    }
}