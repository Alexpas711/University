#include <stdio.h>
#include <cmath>

void main()
{
    float sum = 0, a, t, p;
    for (int n = 2; n < 10; n++)
    {
        printf("n=%d", n);
        printf("%d", n);
        printf("<10");
        t = pow(n, log((float)n));
        printf("t=%f", t);
        p = pow(log((float)n), n);
        printf("p=%f", p);
        a = t / p;
        printf("a=%f", a);
        sum += a;
        printf("sum=%f\n", sum);
    }
    printf("S=%f\n", sum);
}
