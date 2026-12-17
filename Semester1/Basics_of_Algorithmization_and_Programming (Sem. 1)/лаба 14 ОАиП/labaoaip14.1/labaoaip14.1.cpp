#include <iostream>
int main() {
    const int ci = 3;
    const int cj = 3;
    int a[ci][cj] = { { 1, 2, 3 }, { 4, 5, 6 }, {  7, 8, 9 } };
    for (int i = 0; i < ci; i++) {
        for (int j = 0; j < cj; j++) {
            std::cout << a[i][j] << " ";
        }
        std::cout << std::endl;
    }
}
