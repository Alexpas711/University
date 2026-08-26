#ifndef MATHLIB11_H
#define MATHLIB11_H

#ifdef _WIN32
#ifdef BUILDING_MATHLIB11_DLL
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __declspec(dllimport)
#endif
#else
#define EXPORT __attribute__((visibility("default")))
#endif

namespace MathLib11 {
    EXPORT long long factorial(int a);
    EXPORT bool simple(int b);
    EXPORT double powpow(int c, int d);
}
#endif