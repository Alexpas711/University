#include "stdafx.h"
#include "Log.h"
#include "Parm.h"
#include <cstdarg>
#include <ctime>
#include <cstring>
#include <cwchar>

namespace Log
{
    LOG getlog(wchar_t* logfile)
    {
        LOG temp;
        temp.stream->open(logfile);
        temp.logfile = logfile;

        if (!temp.stream->is_open())
            throw ERROR_THROW(112);

        return temp;
    }

    void WriteLine(LOG log, const char* c, ...)
    {
        if (log.stream && log.stream->is_open())
        {
            char buffer[1024];
            va_list args;
            va_start(args, c);
            vsnprintf(buffer, sizeof(buffer), c, args);
            va_end(args);
            *log.stream << buffer;
        }
    }

    void WriteLine(LOG log, const wchar_t* wc, ...)
    {
        if (log.stream && log.stream->is_open())
        {
            wchar_t buffer[1024];
            va_list args;
            va_start(args, wc);
            vswprintf(buffer, sizeof(buffer) / sizeof(wchar_t), wc, args);
            va_end(args);

            char mbBuffer[2048];
            size_t converted = 0;
            wcstombs_s(&converted, mbBuffer, buffer, sizeof(mbBuffer));
            *log.stream << mbBuffer;
        }
    }

    void WriteLog(LOG log)
    {
        time_t rawtime;
        struct tm timeinfo;
        char buffer[100];
        time(&rawtime);
        localtime_s(&timeinfo, &rawtime);
        *log.stream << "Протокол " << std::endl;
        strftime(buffer, 100, "Сформирован: %d.%m.%Y %A %H:%M:%S", &timeinfo);
        *log.stream << buffer << std::endl;
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        char inInfo[PARM_MAX_SIZE];
        char outInfo[PARM_MAX_SIZE];
        char logInfo[PARM_MAX_SIZE];
        wcstombs(inInfo, parm.in, sizeof(inInfo));
        wcstombs(outInfo, parm.out, sizeof(outInfo));
        wcstombs(logInfo, parm.log, sizeof(logInfo));
        *log.stream << "-----Параметры----- " << std::endl;
        *log.stream << "-in:\t" << inInfo << std::endl;
        *log.stream << "-log:\t" << logInfo << std::endl;
        *log.stream << "-out:\t" << outInfo << std::endl;
    }

    void WriteIn(LOG log, In::IN in)
    {
        *log.stream << "-----Исходные данные----- " << std::endl;
        *log.stream << "Количество символов: " << in.size << std::endl;
        *log.stream << "Проигнорировано: " << in.ignore << std::endl;
        *log.stream << "Количество строк: " << in.lines << std::endl;
    }

    void WriteError(LOG log, Error::ERROR error)
    {
        if (error.id == 100 || error.id == 113)
        {
            std::cout << "Ошибка " << error.id << ": " << error.message << "\n";
        }
        else
        {
            (*log.stream) << "Ошибка " << error.id << ": " << error.message << "\n"
                << "Строка " << error.inext.line << ", позиция: " << error.inext.col;
        }
        log.stream->close();
    }

    void Close(LOG log)
    {
        if (log.stream && log.stream->is_open())
        {
            log.stream->close();
        }
    }
}