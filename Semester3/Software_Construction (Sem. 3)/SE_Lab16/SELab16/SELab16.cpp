#include "FST.h"
#include <tchar.h>
#include <locale.h>
#include <iostream>

int _tmain(int argc, TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
    char str1[] = "whiledo{write};";
    char str2[] = "while read read read do{write};";
    char str3[] = "while seek dooooooo{write};";
    char str4[] = "while  read seek do{write};";
    char str5[] = "while readseek do{write};";
    char str6[] = "while read do{write   };";
    char str7[] = "while   readreadseek  do{write};";
    char str8[] = "while read do{write}";
    char str9[] = "while xyz do{write};";

    char* chains[] = { str1, str2, str3, str4, str5, str6, str7, str8, str9 };

    for (int i = 0; i < sizeof(chains) / sizeof(char*); i++)
    {
        FST::FST fst(chains[i], 22,
              FST::NODE(1, FST::RELATION('w', 1)),
              FST::NODE(1, FST::RELATION('h', 2)),
              FST::NODE(1, FST::RELATION('i', 3)),
              FST::NODE(1, FST::RELATION('l', 4)),
              FST::NODE(1, FST::RELATION('e', 5)),
              FST::NODE(4, FST::RELATION(' ', 5), FST::RELATION('r', 6),
                FST::RELATION('s', 9), FST::RELATION('d', 12)),
             FST::NODE(1, FST::RELATION('e', 7)),
              FST::NODE(1, FST::RELATION('a', 8)),
              FST::NODE(1, FST::RELATION('d', 5)),
              FST::NODE(1, FST::RELATION('e', 10)),
             FST::NODE(1, FST::RELATION('e', 11)),
             FST::NODE(1, FST::RELATION('k', 5)),
            FST::NODE(1, FST::RELATION('o', 13)), 
            FST::NODE(2, FST::RELATION('o', 13), FST::RELATION('{', 14)), 
             FST::NODE(1, FST::RELATION('w', 15)),
             FST::NODE(1, FST::RELATION('r', 16)),
             FST::NODE(1, FST::RELATION('i', 17)),
             FST::NODE(1, FST::RELATION('t', 18)),
             FST::NODE(1, FST::RELATION('e', 19)),
             FST::NODE(2, FST::RELATION(' ', 19), FST::RELATION('}', 20)),
             FST::NODE(1, FST::RELATION(';', 21)),
             FST::NODE()
        );

        bool result = FST::execute(fst);

        if (result)
            std::cout << "Цепочка \"" << fst.string << "\" распознана" << std::endl;
        else
            std::cout << "Цепочка \"" << fst.string << "\" НЕ распознана" << std::endl;
    }

    system("pause");
    return 0;
}