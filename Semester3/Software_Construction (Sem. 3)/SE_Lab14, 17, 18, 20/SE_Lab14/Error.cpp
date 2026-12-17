#include "stdafx.h"
#include "Error.h"
namespace Error
{
    // серии ошибок:   0 -  99 - системные ошибки
    //               100 - 109 - ошибки параметров
    //               110 - 119 - ошибки открытия и чтения файлов
    ERROR errors[ERROR_MAX_ENTRY] =  // таблица ошибок
    {
      ERROR_ENTRY(0, "Недопустимый код ошибки"),   
      ERROR_ENTRY(1, "Системный сбой"),
      ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
      ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
      ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
      ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
      ERROR_ENTRY(100, "Параметр -in должен быть задан"),
      ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103),
      ERROR_ENTRY(104, "Превышена длина входного параметра"),
      ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
      ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
      ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
      ERROR_ENTRY(111, "Недопустимый символ в исходном файле (-in)"),
      ERROR_ENTRY(112, "Ошибка при создании файла протокола (-log)"),
      ERROR_ENTRY(113, "Ошибка при создании файла с результатом (-out)"),
      ERROR_ENTRY(114, "Превышен размер таблицы лексем"),
      ERROR_ENTRY(115, "Недопустимый размер таблицы лексем"),
      ERROR_ENTRY(116, "Недопустимый размер таблицы идентификаторов"),
      ERROR_ENTRY(117, "Превышен размер таблицы идентификаторов"),
      ERROR_ENTRY_NODEF(118),
      ERROR_ENTRY(119, "Превышена допустимая длина идентификатора"),
      ERROR_ENTRY(120, "недопустимая лексема"),
      ERROR_ENTRY(121, "идентификатор используется с несовместимым или необъявленным типом данных"),
      ERROR_ENTRY(122, "длина идентификатора превышает 5 символов"),
      ERROR_ENTRY(123, "Превышен допустимый диапазон значения литерала"), ERROR_ENTRY_NODEF(124), ERROR_ENTRY_NODEF(125), ERROR_ENTRY_NODEF(126),
      ERROR_ENTRY_NODEF(127), ERROR_ENTRY_NODEF(128), ERROR_ENTRY_NODEF(129),
      ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
      ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
      ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
      //ошибки грамматики и синтаксического анализатора (600 - 699)
      ERROR_ENTRY(600, "Неверная структура программы"),
      ERROR_ENTRY(601, "Ошибочный оператор"),
      ERROR_ENTRY(602, "Ошибка в выражении"),
      ERROR_ENTRY(603, "Ошибка в параметрах функции"),
      ERROR_ENTRY(604, "Ошибка в параметрах вызываемой функции"),
      ERROR_ENTRY(605, "Тело функции должно завершаться оператором return"),
      ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607), ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
      ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640), ERROR_ENTRY_NODEF10(650),
      ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680), ERROR_ENTRY_NODEF10(690),
      //ошибки преобразования выражений в польскую запись (700 - 709)
      ERROR_ENTRY(700, "Недопустимая лексема в выражении"),
      ERROR_ENTRY(701, "Нарушено чередование операндов и операций в выражении"),
      ERROR_ENTRY(702, "Несбалансированные скобки в выражении"),
      ERROR_ENTRY(703, "Некорректный вызов функции или недопустимая запятая в выражении"),
      ERROR_ENTRY(704, "Выражение не завершено символом ';'"),
      ERROR_ENTRY(705, "Недопустимая позиция выражения в таблице лексем"),
      ERROR_ENTRY(706, "Польская запись длиннее исходного выражения"),
      ERROR_ENTRY_NODEF(707), ERROR_ENTRY_NODEF(708), ERROR_ENTRY_NODEF(709),
      ERROR_ENTRY_NODEF10(710), ERROR_ENTRY_NODEF10(720), ERROR_ENTRY_NODEF10(730), ERROR_ENTRY_NODEF10(740), ERROR_ENTRY_NODEF10(750),
      ERROR_ENTRY_NODEF10(760), ERROR_ENTRY_NODEF10(770), ERROR_ENTRY_NODEF10(780), ERROR_ENTRY_NODEF10(790),
      ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

    ERROR geterror(int id)
    {
        ERROR er;
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
        {
            er = errors[0];
        }
        else
        {
            er = errors[id];
        }
        return er;
    }

    ERROR geterrorin(int id, int line = -1, int col = 0)
    {
        ERROR er;
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
        {
            er = errors[0];
        }
        else
        {
            er = errors[id];
        }
        er.inext.col = col;
        er.inext.line = line;
        return er;
    }
}