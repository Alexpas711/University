#include <iostream>
using namespace std;

struct X {
    int x1;
    int x2;
    int x3;
    int x4;
};
struct Y {
    int y1;
    int y2;
    int y3;
    int y4;
};

void prr(X* x, Y* y) {
    int temp;

    temp = x->x1;
    x->x1 = y->y2;
    y->y2 = temp;

    temp = x->x3;
    x->x3 = y->y4;
    y->y4 = temp;

    temp = x->x2;
    x->x2 = y->y1;
    y->y1 = temp;

    temp = x->x4;
    x->x4 = y->y3;
    y->y3 = temp;
}

void star(X* x, Y* y) {
    int temp;

    temp = (*x).x1;
    (*x).x1 = (*y).y2;
    (*y).y2 = temp;

    temp = (*x).x3;
    (*x).x3 = (*y).y4;
    (*y).y4 = temp;

    temp = (*x).x2;
    (*x).x2 = (*y).y1;
    (*y).y1 = temp;

    temp = (*x).x4;
    (*x).x4 = (*y).y3;
    (*y).y3 = temp;
}

int main() {
    setlocale(LC_ALL, "Russian");
    X x;
    Y y;
    cout << "Введите x1, x2, x3, x4: ";
    cin >> x.x1 >> x.x2 >> x.x3 >> x.x4;
    cout << "Введите y1, y2, y3, y4: ";
    cin >> y.y1 >> y.y2 >> y.y3 >> y.y4;

    cout << "\nЧерез ." << endl;
    int temp;
    temp = x.x1; x.x1 = y.y2; y.y2 = temp;
    temp = x.x3; x.x3 = y.y4; y.y4 = temp;
    temp = x.x2; x.x2 = y.y1; y.y1 = temp;
    temp = x.x4; x.x4 = y.y3; y.y3 = temp;
    cout << "X: " << x.x1 << " " << x.x2 << " " << x.x3 << " " << x.x4 << endl;
    cout << "Y: " << y.y1 << " " << y.y2 << " " << y.y3 << " " << y.y4 << endl;

    temp = x.x1; x.x1 = y.y2; y.y2 = temp;
    temp = x.x3; x.x3 = y.y4; y.y4 = temp;
    temp = x.x2; x.x2 = y.y1; y.y1 = temp;
    temp = x.x4; x.x4 = y.y3; y.y3 = temp;

    cout << "\nЧерез ->" << endl;
    prr(&x, &y);
    cout << "X: " << x.x1 << " " << x.x2 << " " << x.x3 << " " << x.x4 << endl;
    cout << "Y: " << y.y1 << " " << y.y2 << " " << y.y3 << " " << y.y4 << endl;

    prr(&x, &y);

    cout << "\nЧерез *" << endl;
    star(&x, &y);
    cout << "X: " << x.x1 << " " << x.x2 << " " << x.x3 << " " << x.x4 << endl;
    cout << "Y: " << y.y1 << " " << y.y2 << " " << y.y3 << " " << y.y4 << endl;

    return 0;
}