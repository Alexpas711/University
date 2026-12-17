#include <iostream>
#include <tchar.h>
using namespace std;

typedef int    int1;
typedef double double1;
typedef int    type1;  

struct Number
{
    type1 type;
    int1 intnumber;
    double1 doublenumber;
    double1 complexnumber;
    double1 icomplexnumber;
};

bool operator == (Number a, Number b)
{
    if (a.type != b.type) {
        return false;
    }
    if (a.type == 0) {
        return a.intnumber == b.intnumber;
    }
    else if (a.type == 1) {
        return a.doublenumber == b.doublenumber;
    }
    else if (a.type == 2) {
        return (a.complexnumber == b.complexnumber) && (a.icomplexnumber == b.icomplexnumber);
    }
    else {
        return false;
    }
}

bool operator != (Number a, Number b)
{
    return !(a == b);
}

int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_CTYPE, "Russian");

    Number n1 = { 0, 5,  0.0, 0.0,  0.0 };  
    Number n2 = { 1, 0,  3.7, 0.0,  0.0 };  
    Number n3 = { 2, 0,  0.0, 2.0,  3.0 };  

    if (n1 == n1) 
        cout << "истина" << endl;//
    else     
        cout << "ложь" << endl;//

    if (n1 == n2) 
        cout << "истина" << endl;//
    else       
        cout << "ложь" << endl;//

    if (n2 == n3)
        cout << "истина" << endl;
    else      
        cout << "ложь" << endl;

    if (n1 != n1)
        cout << "истина" << endl;
    else     
        cout << "ложь" << endl;

    if (n1 != n2)
        cout << "истина" << endl;
    else   
        cout << "ложь" << endl;

    if (n2 != n3) 
        cout << "истина" << endl;
    else      
        cout << "ложь" << endl;
}
