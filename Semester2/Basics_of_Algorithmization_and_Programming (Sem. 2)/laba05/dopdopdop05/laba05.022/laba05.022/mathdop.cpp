#include "mathdop1.h"

namespace MathLib11 {
    long long factorial(int a) {
        long long buff = 1;
        for (int i = 2; i <= a; i++) {
            buff *= i;
        }
        return buff;
    }

    bool simple(int b) {
        if (b <= 1)
            return false;
        int number = 0;
        for (int i = 1; i <= b; i++) {
            if (b % i == 0) number++;
        }
        return number == 2;
    }

    double powpow(int c, int d) {
        long long result = 1;
        for (int i = 0; i < d; i++) {
            result *= c;
        }
        return result;
    }
}