#include "stdafx.h"
#include "GRB.h"
#include <cstdarg>

namespace GRB
{
    Rule::Chain::Chain(short psize, GRBALPHABET s, ...)
    {
        size = psize;
        nt = new GRBALPHABET[size];
        va_list args;
        va_start(args, s);
        nt[0] = s;
        for (short i = 1; i < size; ++i)
        {
            nt[i] = (GRBALPHABET)va_arg(args, int);
        }
        va_end(args);
    }

    char* Rule::Chain::getCChain(char* b)
    {
        for (int i = 0; i < size; i++)
        {
            b[i] = alphabet_to_char(nt[i]);
        }
        b[size] = 0x00;
        return b;
    }

    Rule::Rule(GRBALPHABET pnn, int piderror, short psize, Chain c, ...)
    {
        nn = pnn;
        iderror = piderror;
        size = psize;
        chains = new Chain[size];
        chains[0] = c;
        va_list args;
        va_start(args, c);
        for (int i = 1; i < size; i++)
        {
            chains[i] = va_arg(args, Chain);
        }
        va_end(args);
    }

    char* Rule::getCRule(char* b, short nchain)
    {
        char bchain[200];
        b[0] = Chain::alphabet_to_char(nn);
        b[1] = '-';
        b[2] = '>';
        b[3] = 0x00;
        chains[nchain].getCChain(bchain);
        strcat_s(b, 205, bchain);
        return b;
    }

    short Rule::getNextChain(GRBALPHABET t, Rule::Chain& pchain, short j)
    {
        short rc = -1;
        while (j < size && chains[j].nt[0] != t)
        {
            ++j;
        }
        rc = (j < size ? j : -1);
        if (rc >= 0)
        {
            pchain = chains[rc];
        }
        return rc;
    }

    Greibach::Greibach(GRBALPHABET pstartN, GRBALPHABET pstbottomT, short psize, Rule r, ...)
    {
        startN = pstartN;
        stbottomT = pstbottomT;
        size = psize;
        rules = new Rule[size];
        rules[0] = r;
        va_list args;
        va_start(args, r);
        for (int i = 1; i < size; i++)
        {
            rules[i] = va_arg(args, Rule);
        }
        va_end(args);
    }

    short Greibach::getRule(GRBALPHABET pnn, Rule& prule)
    {
        short rc = -1;
        short k = 0;
        while (k < size && rules[k].nn != pnn)
        {
            k++;
        }
        if (k < size)
        {
            prule = rules[k];
            rc = k;
        }
        return rc;
    }

    Rule Greibach::getRule(short n)
    {
        Rule rc;
        if (n < size)
        {
            rc = rules[n];
        }
        return rc;
    }

    Greibach getGreibach()
    {
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)

        return Greibach(
            NS('S'), TS('$'), 7,
            Rule(NS('S'), GRB_ERROR_SERIES + 0, 4,
                Rule::Chain(5, TS('m'), TS('{'), NS('N'), TS('}'), TS(';')),
                Rule::Chain(11, TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('B'), TS('}'), TS(';'), NS('S')),
                Rule::Chain(11, TS('s'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('B'), TS('}'), TS(';'), NS('S')),
                Rule::Chain(6, TS('m'), TS('{'), NS('N'), TS('}'), TS(';'), NS('S'))
            ),
            Rule(NS('N'), GRB_ERROR_SERIES + 1, 14,
                Rule::Chain(4, TS('d'), TS('t'), TS('i'), TS(';')),
                Rule::Chain(3, TS('r'), NS('E'), TS(';')),
                Rule::Chain(4, TS('i'), TS('='), NS('E'), TS(';')),
                Rule::Chain(8, TS('d'), TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';')),
                Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('N')),
                Rule::Chain(4, TS('r'), NS('E'), TS(';'), NS('N')),
                Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('N')),
                Rule::Chain(9, TS('d'), TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';'), NS('N')),
                Rule::Chain(4, TS('d'), TS('s'), TS('i'), TS(';')),
                Rule::Chain(5, TS('d'), TS('s'), TS('i'), TS(';'), NS('N')),
                Rule::Chain(8, TS('d'), TS('s'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';')),
                Rule::Chain(9, TS('d'), TS('s'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';'), NS('N')),
                Rule::Chain(3, TS('p'), NS('E'), TS(';')),
                Rule::Chain(4, TS('p'), NS('E'), TS(';'), NS('N'))
            ),
            Rule(NS('B'), GRB_ERROR_SERIES + 5, 7,
                Rule::Chain(3, TS('r'), NS('E'), TS(';')),
                Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('B')),
                Rule::Chain(5, TS('d'), TS('s'), TS('i'), TS(';'), NS('B')),
                Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('B')),
                Rule::Chain(4, TS('p'), NS('E'), TS(';'), NS('B')),
                Rule::Chain(9, TS('d'), TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';'), NS('B')),
                Rule::Chain(9, TS('d'), TS('s'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';'), NS('B'))
            ),
            Rule(NS('E'), GRB_ERROR_SERIES + 2, 8,
                Rule::Chain(1, TS('i')),
                Rule::Chain(1, TS('l')),
                Rule::Chain(3, TS('('), NS('E'), TS(')')),
                Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
                Rule::Chain(2, TS('i'), NS('M')),
                Rule::Chain(2, TS('l'), NS('M')),
                Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),
                Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M'))
            ),
            Rule(NS('M'), GRB_ERROR_SERIES + 2, 4,
                Rule::Chain(2, TS('+'), NS('E')),
                Rule::Chain(2, TS('-'), NS('E')),
                Rule::Chain(2, TS('*'), NS('E')),
                Rule::Chain(2, TS('/'), NS('E'))
            ),
            Rule(NS('F'), GRB_ERROR_SERIES + 3, 4,
                Rule::Chain(2, TS('t'), TS('i')),
                Rule::Chain(4, TS('t'), TS('i'), TS(','), NS('F')),
                Rule::Chain(2, TS('s'), TS('i')),
                Rule::Chain(4, TS('s'), TS('i'), TS(','), NS('F'))
            ),
            Rule(NS('W'), GRB_ERROR_SERIES + 4, 4,
                Rule::Chain(1, TS('i')),
                Rule::Chain(1, TS('l')),
                Rule::Chain(3, TS('i'), TS(','), NS('W')),
                Rule::Chain(3, TS('l'), TS(','), NS('W'))
            )
        );

#undef NS
#undef TS
    }
}
