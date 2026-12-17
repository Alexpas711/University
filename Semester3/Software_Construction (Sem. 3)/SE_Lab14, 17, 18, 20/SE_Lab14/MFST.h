#pragma once
#include <iostream>
#include <iomanip>
#include <stack>
#include <vector>
#include <string>
#include "LT.h"
#include "IT.h"
#include "Lex.h"
#include "GRB.h"

#define MFST_DIAGN_NUMBER   3       
#define MFST_DIAGN_MAXSIZE  ERROR_MAXSIZE_MESSAGE

class MFSTSTSTACK : public std::stack<short> {
public:
    using std::stack<short>::c;
};


#define MFST_TRACE_START std::cout << std::setw(4) << std::left << "Шаг" << ": " \
    << std::setw(20) << std::left << "Правило" \
    << std::setw(30) << std::left << "Входная лента" \
    << std::setw(20) << std::left << "Стек" \
    << std::endl;

namespace MFST
{
    struct MfstState
    {
        short lenta_position;
        short nrule;
        short nrulechain;
        MFSTSTSTACK st;
        MFSTSTSTACK sto;    // номера правил, породивших символы стека (для точной диагностики)

        MfstState();
        MfstState(short pposition, MFSTSTSTACK pst, short pnrulechain);
        MfstState(short pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain);
        MfstState(short pposition, short pnrule, short pnrulechain);
    };

    class MfstStateStack : public std::stack<MfstState> {
    public:
        using std::stack<MfstState>::c;
    };

    struct Mfst
    {
        enum RC_STEP
        {
            NS_OK,
            NS_NORULE,
            NS_NORULECHAIN,
            NS_ERROR,
            TS_OK,
            TS_NOK,
            LENTA_END,
            SURPRISE
        };

        struct MfstDiagnosis
        {
            short lenta_position;
            RC_STEP rc_step;
            short nrule;
            short nrule_chain;

            MfstDiagnosis();
            MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain);
        };

        GRBALPHABET* lenta;
        short lenta_position;
        short nrule;
        short nrulechain;
        short lenta_size;
        GRB::Greibach greibach;
        LEX::LEX lex;
        MFSTSTSTACK st;
        MFSTSTSTACK sto;    
        MfstStateStack storestate;
        MfstDiagnosis diagnosis[MFST_DIAGN_NUMBER];
        std::vector<std::string> errors;   


        Mfst();
        Mfst(LEX::LEX plex, GRB::Greibach pgreibach);

        char* getCSt(char* buf);
        char* getCLenta(char* buf, short pos, short n = 25);
        char* getDiagnosis(short n, char* buf);

        bool savestate();
        bool reststate();
        bool push_chain(GRB::Rule::Chain chain);

        RC_STEP step();
        bool start();
        bool savediagnosis(RC_STEP prc_step);
        void printdiagnosis();            
        void printrules();
    };
}
