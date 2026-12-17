#include "stdafx.h"
#include "PolishNotation.h"
#include <stack>
#include <vector>

int getPriority(char ch)
{
    if (ch == LEX_PLUS || ch == LEX_MINUS)
        return 2;
    if (ch == LEX_STAR || ch == LEX_DIRSLASH)
        return 3;
    return 0;                                   
}

bool PolishNotation(int lextable_pos, LT::LexTable& lextable, IT::IdTable& idtable)
{
    std::stack<LT::Entry> st;                  
    std::vector<LT::Entry> buf;                 
    std::stack<int> commaCount;                 
    int semicolonPos = -1;

    for (int i = lextable_pos; i < lextable.size; i++)
    {
        LT::Entry cur = lextable.table[i];

        if (cur.lexema == LEX_SEMICOLON)
        {
            semicolonPos = i;
            while (!st.empty())                 
            {
                if (st.top().lexema == LEX_LEFTHESIS || st.top().lexema == LEX_ID)
                    return false;             
                buf.push_back(st.top());
                st.pop();
            }
            break;
        }

        if (cur.lexema == LEX_ID && cur.idxTi != LT_TI_NULLIDX && idtable.table[cur.idxTi].idtype == IT::F)
        {
            st.push(cur);                      
            commaCount.push(1);
        }
        else if (cur.lexema == LEX_ID || cur.lexema == LEX_LITERAL)
        {
            buf.push_back(cur);                
        }
        else if (cur.lexema == LEX_LEFTHESIS)
        {
            st.push(cur);
        }
        else if (cur.lexema == LEX_COMMA)
        {
            while (!st.empty() && st.top().lexema != LEX_LEFTHESIS)
            {
                buf.push_back(st.top());
                st.pop();
            }
            if (commaCount.empty())
                return false;                  
            commaCount.top()++;
        }
        else if (cur.lexema == LEX_RIGHTHESIS)
        {
            while (!st.empty() && st.top().lexema != LEX_LEFTHESIS)
            {
                buf.push_back(st.top());
                st.pop();
            }
            if (st.empty())
                return false;                   
            st.pop();                       

            if (!st.empty() && st.top().lexema == LEX_ID)    
            {
                LT::Entry at;
                at.lexema = LEX_AT;
                at.sn = cur.sn;
                at.arity = commaCount.top();
                commaCount.pop();
                buf.push_back(at);             
                buf.push_back(st.top());        
                st.pop();
            }
        }
        else if (getPriority(cur.lexema) > 0)
        {
            while (!st.empty() && getPriority(st.top().lexema) >= getPriority(cur.lexema))
            {
                buf.push_back(st.top());
                st.pop();
            }
            st.push(cur);
        }
        else
            return false;                       
    }

    if (semicolonPos == -1)
        return false;                          
    LT::Entry semicolon = lextable.table[semicolonPos];
    int p = lextable_pos;
    for (size_t i = 0; i < buf.size(); i++)
        lextable.table[p++] = buf[i];
    lextable.table[p++] = semicolon;
    for (; p <= semicolonPos; p++)
        lextable.table[p].lexema = LEX_FILL;

    for (int i = lextable_pos; lextable.table[i].lexema != LEX_SEMICOLON; i++)
    {
        std::cout << lextable.table[i].lexema;
        if (lextable.table[i].lexema == LEX_AT)
            std::cout << lextable.table[i].arity;
    }
    std::cout << ";" << std::endl;
    return true;
}

std::vector<int> FindExpressions(LT::LexTable& lextable)
{
    std::vector<int> res;
    for (int i = 0; i + 1 < lextable.size; i++)
    {
        char c = lextable.table[i].lexema;
        if (c == LEX_EQUALS || c == LEX_RETURN || c == LEX_PRINT)
            res.push_back(i + 1);
    }
    return res;
}
void PrintLexTable(LT::LexTable& lextable)
{
    int line = -1;
    for (int i = 0; i < lextable.size && lextable.table[i].lexema != '$'; i++)
    {
        if (lextable.table[i].sn != line)
        {
            line = lextable.table[i].sn;
            std::cout << "\n" << std::right << std::setw(2) << std::setfill('0') << line << " " << std::setfill(' ');
        }
        std::cout << lextable.table[i].lexema;
        if (lextable.table[i].lexema == LEX_AT)
            std::cout << lextable.table[i].arity;
    }
    std::cout << std::endl;
}