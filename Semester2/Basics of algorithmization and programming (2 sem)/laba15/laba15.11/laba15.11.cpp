#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

void quickSort(vector<int> &C, int first, int last) {
    int mid, count;
    int f = first, l = last;
    mid = C[(f + l) / 2];
    do {
        while (C[f] < mid) f++;
        while (C[l] > mid) l--;
        if (f <= l) {
            count = C[f];
            C[f] = C[l];
            C[l] = count;
            f++;
            l--;
        }
    } while (f < l);
    if (first < l) quickSort(C, first, l);
    if (f < last) quickSort(C, f, last);
}

void Merge(vector<int> &C, int first, int last) {   
    int middle, start, final, j;
    int* mas = new int[100];
    middle = (first + last) / 2; 			
    start = first; 					
    final = middle + 1; 				
    for (j = first; j <= last; j++)		 
        if ((start <= middle) && ((final > last) || (C[start] < C[final]))) {
            mas[j] = C[start];
            start++;
        }
        else {
            mas[j] = C[final];
            final++;
        }
    for (j = first; j <= last; j++)  C[j] = mas[j]; 
    delete[]mas;
};
void MergeSort(vector<int> &C, int first, int last) { 
    if (first < last)
    {
        MergeSort(C, first, (first + last) / 2); 	
        MergeSort(C, (first + last) / 2 + 1, last); 	
        Merge(C, first, last); 				
    }
};

int main() {
    setlocale(LC_CTYPE, "Russian");
    int n, m;

    cout << "Введите количество элементов массива A: ";
    cin >> n;
    vector<int> A(n);
    cout << "Введите элементы массива A: ";
    for (int i = 0; i < n; i++)
        cin >> A[i];

    cout << "Введите количество элементов массива B: ";
    cin >> m;
    vector<int> B(m);
    cout << "Введите элементы массива B: "; 
    for (int i = 0; i < m; i++)
        cin >> B[i];                      

    vector<int> C;
    for (int x : A)
        if (x % 2 != 0)
            C.push_back(x);
    for (int x : B)
        if (x % 2 == 0)
            C.push_back(x);

    cout << "Массив C до сортировки: ";
    for (int x : C)
        cout << x << " ";
    cout << endl;

    vector<int> C1 = C;
    vector<int> C2 = C;
    
    clock_t start, finish;

    cout << "Массив C после сортировки слиянием: ";
    start = clock();
    MergeSort(C1, 0, C1.size() - 1);
    finish = clock();
    for (int x : C1)
        cout << x << " ";
    cout << endl;
    cout << "Время: " << (double)(finish - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
    system("pause");


    cout << "Массив C после быстрой сортировки: ";
    start = clock();
    quickSort(C2, 0, C2.size() - 1);
    finish = clock();
    for (int x : C2)
        cout << x << " ";
    cout << endl;
    cout << "Время: " << (double)(finish - start) / CLOCKS_PER_SEC * 1000 << " мс" << endl;
    system("pause");
    return 0;
}