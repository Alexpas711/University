#include "stdafx.h"
#include "In.h"
#include "Error.h"
#include <fstream>

namespace In
{
    IN getin(wchar_t* infile)
    {
        IN in;
        ifstream file(infile, std::ios::binary);

        if (!file)
            throw ERROR_THROW(110);

        in.size = 0;
        in.lines = 1;  
        in.ignore = 0;
        in.text = new unsigned char[IN_MAX_LEN_TEXT];

        int table[256] = IN_CODE_TABLE;
        for (int i = 0; i < 256; i++) in.code[i] = table[i];

        int line = 1;  
        int col = 0;   
        int pos = 0;   

        unsigned char ch;
        while (file.read((char*)&ch, 1))
        {
            col++; 

            if (ch == '\r')
            {
                in.ignore++;
                col--; 
                continue;
            }

            
            if (ch == IN_CODE_ENDL)
            {
                in.lines++;
                in.text[pos++] = ch;
                in.size++;
                line++;
                col = 0; 
                continue;
            }

            int code = in.code[ch];

            if (code == IN::F)
            {
                delete[] in.text;
                throw ERROR_THROW_IN(111, line, col);
            }
            else if (code == IN::I)
            {
                in.ignore++;
            }
            else if (code == IN::T)
            {
                in.text[pos++] = ch;
                in.size++;
            }
            else
            {
                in.text[pos++] = (unsigned char)code;
                in.size++;
            }
        }

        in.text[pos] = '\0';
        file.close();
        return in;
    }
}