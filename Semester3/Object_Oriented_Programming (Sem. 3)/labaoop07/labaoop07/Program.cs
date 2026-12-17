using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace labaoop07
{
    interface IFilter
    {
        bool IsMatch(string text);
    }

    class ContainsFilter : IFilter
    {
        private string Item { get; set; }

        public ContainsFilter ( string item)
        {
            Item = item;
        }

        public bool IsMatch(string text)
        {
            return text.Contains(Item);
        }
    }
    class LengthFilter : IFilter
    {
        private int LengthStr { get; set; }
        public LengthFilter(int lengthStr)
        {
            LengthStr = lengthStr;
        }

        public bool IsMatch(string text)
        { 
            return text.Length == LengthStr; 
        }
    }
    class TextProcessor
    {
        private IFilter[] Filters { get; set; }

        public TextProcessor(IFilter[] filters)
        {
            Filters = filters;
        }
        public bool Process(string text)
        {
            foreach (IFilter filter in Filters)
            {
                if (!filter.IsMatch(text))
                {
                    return false; 
                }
            }
            return true; 
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
            List<string> words = new List<string>
    {
        "Hello",
        "World",
        "HELLOWORLD",
        "HiWoRlD",
        "Alex",
        "HI",
    };

            IFilter containsFilter = new ContainsFilter("H");
            IFilter lengthFilter = new LengthFilter(5);

            Console.WriteLine("Фильтр по подстроке 'H':");
            foreach (string word in words)
            {
                if (containsFilter.IsMatch(word))
                {
                    Console.WriteLine(word);
                }
            }

            Console.WriteLine();
            Console.WriteLine("Фильтр по длине 5:");
            foreach (string word in words)
            {
                if (lengthFilter.IsMatch(word))
                {
                    Console.WriteLine(word);
                }
            }

            IFilter[] filters = new IFilter[] { containsFilter, lengthFilter };
            TextProcessor processor = new TextProcessor(filters);

            Console.WriteLine();
            Console.WriteLine("TextProcessor (содержит 'H' И длина 5):");
            foreach (string word in words)
            {
                if (processor.Process(word))
                {
                    Console.WriteLine(word);
                }
            }

            Console.ReadKey();
        }
    }
}
