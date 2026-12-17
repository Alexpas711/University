#pragma once
#include <fstream>
#include <cstdarg>
#include "Parm.h"
#include "In.h"
#include "Error.h"

#pragma warning(disable: 4996)

namespace Log
{
    struct LOG
    {
        wchar_t* logfile;
        std::ofstream* stream;

        LOG()
        {
            this->logfile = new wchar_t[PARM_MAX_SIZE];
            this->stream = new std::ofstream;
        }
    };

    LOG getlog(wchar_t* logfile);
    void WriteLine(LOG log, const char* c, ...);
    void WriteLine(LOG log, const wchar_t* c, ...);
    void WriteLog(LOG log);
    void WriteParm(LOG log, Parm::PARM parm);
    void WriteIn(LOG log, In::IN in);
    void WriteError(LOG log, Error::ERROR error);
    void Close(LOG log);
}