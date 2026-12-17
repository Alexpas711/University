#pragma once
namespace Call {
    int __cdecl   funcA(int a, int b, int c);
    int __stdcall cstd(int& a, int b, int c);
    int __fastcall cfst(int a, int b, int c, int d);
}