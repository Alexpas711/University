#include <iostream>
#include <cstdlib>

int main()
{
    int size = 7;

    int* megamassiv = (int*)malloc(size * sizeof(int));

    int togemega[] = { 1, 2, 3, 4, 5, 6, 7 };

    for (int i = 0; i < size; i++)
        megamassiv[i] = togemega[i];

    for (int i = 0; i < size; i++)
        std::cout << megamassiv[i] << " ";

    free(megamassiv);
}

