#pragma once

#ifdef _WIN32
#  ifdef BUILDING_MATHLIB_DLL
#    define DLL_EXPORT __declspec(dllexport)
#  else
#    define DLL_EXPORT __declspec(dllimport)
#  endif
#else
#  define DLL_EXPORT
#endif

namespace Mathlib {
    DLL_EXPORT double add(double a, double b);
}
