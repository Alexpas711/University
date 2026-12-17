#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    int ab = a + b;

    register int x = a;
    register int y = b;
    register int xy = x * y;  

    cout << ab << " " << xy << endl;
    return 0;
}