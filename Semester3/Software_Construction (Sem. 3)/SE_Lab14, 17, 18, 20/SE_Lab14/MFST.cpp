#include "stdafx.h"
#include "MFST.h"

int FST_TRACE_n = -1;
char rbuf[205], sbuf[205], lbuf[1024];

#define NS(n)  GRB::Rule::Chain::N(n)
#define TS(n)  GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)

#define MFST_TRACE1 std::cout << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
    << std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain) \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
    << std::setw(20) << std::left << getCSt(sbuf) \
    << std::endl;

#define MFST_TRACE2 std::cout << std::setw(4) << std::left << FST_TRACE_n << ": " \
    << std::setw(20) << std::left << " " \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
    << std::setw(20) << std::left << getCSt(sbuf) \
    << std::endl;

#define MFST_TRACE3 std::cout << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
    << std::setw(20) << std::left << " " \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
    << std::setw(20) << std::left << getCSt(sbuf) \
    << std::endl;

#define MFST_TRACE4(c) std::cout << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
    << std::setw(20) << std::left << c << std::endl;

#define MFST_TRACE5(c) std::cout << std::setw(4) << std::left << FST_TRACE_n << ": " \
    << std::setw(20) << std::left << c << std::endl;

#define MFST_TRACE6(c, k) std::cout << std::setw(4) << std::left << FST_TRACE_n << ": " \
    << std::setw(20) << std::left << c << k << std::endl;

#define MFST_TRACE7 std::cout << std::setw(4) << std::left << state.lenta_position << ": " \
    << std::setw(20) << std::left << rule.getCRule(rbuf, state.nrulechain) \
    << std::endl;

namespace MFST
{
    MfstState::MfstState()
    {
        lenta_position = 0;
        nrule = -1;
        nrulechain = -1;
    }

    MfstState::MfstState(short pposition, MFSTSTSTACK pst, short pnrulechain)
    {
        lenta_position = pposition;
        st = pst;
        nrule = -1;
        nrulechain = pnrulechain;
    }

    MfstState::MfstState(short pposition, short pnrule, short pnrulechain)
    {
        lenta_position = pposition;
        nrule = pnrule;
        nrulechain = pnrulechain;
    }

    MfstState::MfstState(short pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain)
    {
        lenta_position = pposition;
        st = pst;
        nrule = pnrule;
        nrulechain = pnrulechain;
    }

    Mfst::MfstDiagnosis::MfstDiagnosis()
    {
        lenta_position = -1;
        rc_step = SURPRISE;
        nrule = -1;
        nrule_chain = -1;
    }

    Mfst::MfstDiagnosis::MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain)
    {
        lenta_position = plenta_position;
        rc_step = prc_step;
        nrule = pnrule;
        nrule_chain = pnrule_chain;
    }

    Mfst::Mfst()
    {
        lenta = nullptr;
        lenta_position = 0;
        nrule = -1;
        nrulechain = -1;
        lenta_size = 0;
    }

    Mfst::Mfst(LEX::LEX plex, GRB::Greibach pgreibach)
    {
        greibach = pgreibach;
        lex = plex;
        ::FST_TRACE_n = -1;
        lenta_size = static_cast<short>(lex.lextable.size);
        lenta = new GRBALPHABET[lenta_size];

        for (int k = 0; k < lenta_size; k++)
        {
            lenta[k] = GRB::Rule::Chain::T(lex.lextable.table[k].lexema);
        }

        lenta_position = 0;
        st.push(greibach.stbottomT);
        st.push(greibach.startN);
        sto.push(0);
        sto.push(0);
        nrulechain = -1;
    }

    char* Mfst::getCSt(char* buf)
    {
        int i = 0;
        for (int k = (signed)st.size() - 1; k >= 0 && i < 200; --k, ++i)
        {
            short p = st.c[k];
            buf[i] = GRB::Rule::Chain::alphabet_to_char(p);
        }
        buf[i] = 0x00;
        return buf;
    }

    char* Mfst::getCLenta(char* buf, short pos, short n)
    {
        short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
        for (i = pos; i < k; i++)
        {
            buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
        }
        buf[i - pos] = 0x00;
        return buf;
    }

    char* Mfst::getDiagnosis(short n, char* buf)
    {
        char* rc = (char*)"";
        int errid = 0;
        int lpos = -1;
        if (n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0)
        {
            if (diagnosis[n].nrule >= 0)
            {
                errid = greibach.getRule(diagnosis[n].nrule).iderror;
                Error::ERROR err = Error::geterror(errid);
                int line = lex.lextable.table[lpos].sn;
                if (diagnosis[n].rc_step == TS_NOK && lpos > 0 && lex.lextable.table[lpos - 1].sn < line)
                {
                    line = lex.lextable.table[lpos - 1].sn;
                }
                sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, %s", err.id, line, err.message);
                rc = buf;
            }
        }
        return rc;
    }

    bool Mfst::savestate()
    {
        MfstState state(lenta_position, st, nrule, nrulechain);
        state.sto = sto;
        storestate.push(state);
        MFST_TRACE6("SAVESTATE: ", storestate.size());
        return true;
    }

    bool Mfst::reststate()
    {
        bool rc = false;
        MfstState state;
        if ((rc = (storestate.size() > 0)))
        {
            state = storestate.top();
            lenta_position = state.lenta_position;
            st = state.st;
            sto = state.sto;
            nrule = state.nrule;
            nrulechain = state.nrulechain;
            storestate.pop();
            MFST_TRACE5("RESSTATE");
            MFST_TRACE2;
        }
        return rc;
    }

    bool Mfst::push_chain(GRB::Rule::Chain chain)
    {
        for (int k = chain.size - 1; k >= 0; k--)
        {
            st.push(chain.nt[k]);
            sto.push(nrule);
        }
        return true;
    }

    Mfst::RC_STEP Mfst::step()
    {
        RC_STEP rc = SURPRISE;
        if (lenta_position < lenta_size)
        {
            if (ISNS(st.top()))
            {
                GRB::Rule rule;
                if ((nrule = greibach.getRule(st.top(), rule)) >= 0)
                {
                    GRB::Rule::Chain chain;
                    if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, nrulechain + 1)) >= 0)
                    {
                        MFST_TRACE1;
                        savestate();
                        st.pop();
                        sto.pop();
                        push_chain(chain);
                        rc = NS_OK;
                        MFST_TRACE2;
                    }
                    else
                    {
                        MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE");
                        savediagnosis(NS_NORULECHAIN);
                        rc = reststate() ? NS_NORULECHAIN : NS_NORULE;
                    }
                }
                else
                {
                    rc = NS_ERROR;
                }
            }
            else if ((st.top() == lenta[lenta_position]))
            {
                lenta_position++;
                st.pop();
                sto.pop();
                nrulechain = -1;
                rc = TS_OK;
                MFST_TRACE3;
            }
            else
            {
                MFST_TRACE4("TS_NOK/NS_NORULECHAIN");
                {
                    short savedRule = nrule;
                    if (!sto.empty()) nrule = sto.top();
                    savediagnosis(TS_NOK);
                    nrule = savedRule;
                }
                rc = reststate() ? TS_NOK : NS_NORULE;
            }
        }
        else
        {
            rc = LENTA_END;
            MFST_TRACE4("LENTA_END");
        }
        return rc;
    }

    bool Mfst::start()
    {
        bool rc = false;
        RC_STEP rc_step = SURPRISE;
        errors.clear();

        rc_step = step();
        while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK)
        {
            rc_step = step();
        }

        switch (rc_step)
        {
        case LENTA_END:
            MFST_TRACE4("----->LENTA_END");
            if (st.empty())
            {
                std::cout << std::setw(4) << std::left << 0 << ": всего строк " << lenta_size << ", синтаксический анализ выполнен без ошибок" << std::endl;
                rc = true;
            }
            break;
        case NS_NORULE:      MFST_TRACE4("----->NS_NORULE"); break;
        case NS_NORULECHAIN: MFST_TRACE4("----->NS_NORULECHAIN"); break;
        case NS_ERROR:       MFST_TRACE4("----->NS_ERROR"); break;
        case SURPRISE:       MFST_TRACE4("----->SURPRISE"); break;
        default: break;
        }
        if (!rc)
        {
            printdiagnosis();
        }
        return rc;
    }

    void Mfst::printdiagnosis()
    {
        char buf[MFST_DIAGN_MAXSIZE];
        errors.clear();
        for (short n = 0; n < MFST_DIAGN_NUMBER; n++)
        {
            char* d = getDiagnosis(n, buf);
            if (d[0] == '\0')
            {
                continue;
            }
            std::string msg = d;
            bool dup = false;
            for (size_t k = 0; k < errors.size(); k++)
            {
                if (errors[k] == msg) dup = true;
            }
            if (!dup)
            {
                errors.push_back(msg);
            }
        }

        if (errors.empty())
        {
            Error::ERROR err = Error::geterror(GRB_ERROR_SERIES + 0);
            int line = (lenta_size > 0) ? lex.lextable.table[lenta_size - 1].sn : 0;
            sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, %s", err.id, line, err.message);
            errors.push_back(buf);
        }

        for (size_t k = 0; k < errors.size(); k++)
        {
            std::cout << (k == 0 ? "ОШИБКА " : "   возможная причина: ") << errors[k] << std::endl;
        }
    }

    bool Mfst::savediagnosis(RC_STEP prc_step)
    {
        bool rc = false;
        short k = 0;
        while (k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position)
        {
            k++;
        }
        if (rc = (k < MFST_DIAGN_NUMBER))
        {
            diagnosis[k] = MfstDiagnosis(lenta_position, prc_step, nrule, nrulechain);
            for (short j = k + 1; j < MFST_DIAGN_NUMBER; j++)
            {
                diagnosis[j].lenta_position = -1;
            }
        }
        return rc;
    }

    void Mfst::printrules()
    {
        MfstState state;
        GRB::Rule rule;
        for (unsigned short k = 0; k < storestate.size(); k++)
        {
            state = storestate.c[k];
            rule = greibach.getRule(state.nrule);
            MFST_TRACE7;
        }
    }
}