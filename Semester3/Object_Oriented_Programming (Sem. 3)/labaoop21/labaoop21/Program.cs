using System;
using System.Diagnostics;
using System.Threading.Tasks;

class Program
{
    static async Task Main(string[] args)
    {
        int[] arr1 = { 1, 4, 5, 20, 30, 2, 8 };
        int[] arr2 = { 1, 6, 7, 35, 15, 8, 4 };

        int[] ParArr1 = (int[])arr1.Clone();
        int[] ParArr2 = (int[])arr2.Clone();
        Stopwatch swPar = Stopwatch.StartNew();
        Task<int[]> task1 = BubbleSort(ParArr1);
        Task<int[]> task2 = BubbleSort(ParArr2);
        await Task.WhenAll(task1, task2);
        swPar.Stop();
        Console.WriteLine($"Параллельно arr1: {string.Join(", ", ParArr1)}");
        Console.WriteLine($"Параллельно arr2: {string.Join(", ", ParArr2)}");
        Console.WriteLine($"Время параллельной сортировки: {swPar.ElapsedMilliseconds} мс\n");

        int[] seqArr1 = (int[])arr1.Clone();
        int[] seqArr2 = (int[])arr2.Clone();
        Stopwatch swSeq = Stopwatch.StartNew();
        await BubbleSort(seqArr1);
        await BubbleSort(seqArr2);
        swSeq.Stop();
        Console.WriteLine($"Последовательно arr1: {string.Join(", ", seqArr1)}");
        Console.WriteLine($"Последовательно arr2: {string.Join(", ", seqArr2)}");
        Console.WriteLine($"Время последовательной сортировки: {swSeq.ElapsedMilliseconds} мс\n");

        Console.WriteLine($"Разница (последовательно - параллельно): {swSeq.ElapsedMilliseconds - swPar.ElapsedMilliseconds} мс");
    }

    static async Task<int[]> BubbleSort(int[] array)
    {
        int n = array.Length;
        for (int i = 0; i < n - 1; i++)
        {
            bool swap = false;
            for (int j = 0; j < n - 1 - i; j++)
            {
                if (array[j] > array[j + 1])
                {
                    (array[j], array[j + 1]) = (array[j + 1], array[j]);
                    swap = true;
                    await Task.Delay(100);
                }
            }
            if (!swap)
            {
                break;
            }
        }
        return array;
    }
}
