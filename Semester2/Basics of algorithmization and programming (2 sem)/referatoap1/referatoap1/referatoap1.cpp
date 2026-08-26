#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <random>
using namespace std;

//сортировки

template<typename T>
void bubbleSort(vector<T>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
}

template<typename T>
void insertionSort(vector<T>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

template<typename T>
void selectionSort(vector<T>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIndex])
                minIndex = j;
        swap(a[i], a[minIndex]);
    }
}

template<typename T>
void quickSort(vector<T>& a, int l, int r) {
    int i = l, j = r;
    T pivot = a[(l + r) / 2];

    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) swap(a[i++], a[j--]);
    }

    if (l < j) quickSort(a, l, j);
    if (i < r) quickSort(a, i, r);
}

//время

template<typename T, typename Func>
double measure(vector<T> arr, Func f) {
    clock_t start = clock();
    f(arr);
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

//main

int main() {
    const int N = 1000;
    mt19937 rng(42);
    uniform_real_distribution<double> dist(0.0, 1.0);

    //одинаковое распределение для всех числовых типов
    vector<int> baseInt(N);
    vector<double> baseDouble(N);
    vector<long> baseLong(N);
    vector<float> baseFloat(N);
    vector<short> baseShort(N);

    for (int i = 0; i < N; i++) {
        double x = dist(rng) * 100000;

        baseInt[i] = (int)x;
        baseDouble[i] = x;
        baseLong[i] = (long)x;
        baseFloat[i] = (float)x;
        baseShort[i] = (short)((int)x % 32767);
    }

    //строки
    vector<string> baseStr(N);
    const string chars = "abcdefghijklmnopqrstuvwxyz";

    for (int i = 0; i < N; i++) {
        string s(8, 'a');
        for (char& c : s)
            c = chars[rng() % chars.size()];
        baseStr[i] = s;
    }

    //вывод

    auto test = [&](auto& arr, const string& name) {
        cout << "\n " << name << " \n";
        cout << "Bubble:    " << measure(arr, [](auto& a) { bubbleSort(a); }) << " ms\n";
        cout << "Insertion: " << measure(arr, [](auto& a) { insertionSort(a); }) << " ms\n";
        cout << "Selection: " << measure(arr, [](auto& a) { selectionSort(a); }) << " ms\n";
        cout << "Quick:     " << measure(arr, [](auto& a) { quickSort(a, 0, a.size() - 1); }) << " ms\n";
        };

    test(baseInt, "int");
    test(baseDouble, "double");
    test(baseLong, "long");
    test(baseFloat, "float");
    test(baseShort, "short");
    test(baseStr, "string");

    return 0;
}
