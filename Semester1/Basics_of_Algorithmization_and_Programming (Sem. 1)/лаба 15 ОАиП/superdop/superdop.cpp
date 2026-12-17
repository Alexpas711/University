#include <iostream>

int main()
{
    int size = 7;
    int* megamassiv = new int[size] { 1, 2, 3, 4, 5, 6, 7 };

    for (int i = 0; i < size; i++)
        std::cout << megamassiv[i] << " ";

    delete[] megamassiv;
}
