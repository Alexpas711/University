#include "stdafx.h"
#include "MFST.h"
#include "PolishNotation.h"
// return, ошибки ввода,
int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");

    Log::LOG log = Log::LOG();
    Out::OUT out = Out::INIOUT;

    LT::LexTable lextable = LT::Create(LT_MAXSIZE);
    IT::IdTable idtable = IT::Create(TI_MAXSIZE);

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);

        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);
        Lexer::Run(lextable, idtable, in, parm);

        int lastLine = (lextable.size > 0) ? lextable.table[lextable.size - 1].sn : 1;
        LT::Add(lextable, { '$', lastLine });
        LEX::LEX lex;
        lex.lextable = lextable;
        lex.idtable = idtable;

        MFST_TRACE_START
            MFST::Mfst mfst(lex, GRB::getGreibach());

        bool syntaxOk = mfst.start();

        if (syntaxOk)
        {
            mfst.printrules();
        }
        else
        {
            for (size_t k = 0; k < mfst.errors.size(); k++)
            {
                Log::WriteLine(log, "%s\n", mfst.errors[k].c_str());
            }
        }

        Log::WriteLine(log, syntaxOk
            ? "\nСинтаксический анализ выполнен без ошибок\n"
            : "\nСинтаксический анализ: обнаружены ошибки\n");
        if (syntaxOk)
        {
            std::cout << "\nПОСТРОЕНИЕ ПОЛЬСКОЙ ЗАПИСИ" << std::endl;
            std::vector<int> expressions = FindExpressions(lextable);
            int built = 0;
            for (size_t k = 0; k < expressions.size(); k++)
            {
                if (PolishNotation(expressions[k], lextable, idtable))
                {
                    std::cout << expressions[k] << ": польская запись построена" << std::endl;
                    built++;
                }
                else
                {
                    std::cout << expressions[k] << ": польская запись не построена" << std::endl;
                }
            }
            std::cout << "\nТАБЛИЦА ЛЕКСЕМ ПОСЛЕ ПРЕОБРАЗОВАНИЯ В ПОЛИЗ";
            PrintLexTable(lextable);
            Log::WriteLine(log, "Польская запись построена для %d из %d выражений\n", built, (int)expressions.size());
        }
        Log::Close(log);
    }
    catch (Error::ERROR e)
    {
        Log::WriteError(log, e);
        std::cout << "Ошибка " << e.id << ": " << e.message << "\n";
        if (e.inext.line != -1)
        {
            std::cout << "Строка: " << e.inext.line << ", Позиция: " << e.inext.col << "\n";
        }

        Log::Close(log);
    }

    LT::Delete(lextable);
    IT::Delete(idtable);

    system("pause");
    return 0;
}