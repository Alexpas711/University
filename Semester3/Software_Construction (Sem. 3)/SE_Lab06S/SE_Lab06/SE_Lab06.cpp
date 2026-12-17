#include <iostream>
#include <locale>
#include "..\SE_Lab06L\Dictionary.h"
#pragma comment(lib, "..\\x64\\Debug\\SE_Lab06L.lib")

#if defined(TEST_CREATE_01)   + defined(TEST_CREATE_02)   + \
    defined(TEST_ADDENTRY_03) + defined(TEST_ADDENTRY_04) + \
    defined(TEST_GETENTRY_05) + defined(TEST_GETENTRY_06) + \
    defined(TEST_UPDENTRY_07) + defined(TEST_UPDENTRY_08) + \
    defined(TEST_DICTIONARY)  > 1
#error "Должен быть определён только один тестовый макрос!"
#endif

int main()
{
    setlocale(LC_ALL, "RU");

    try
    {
#if defined(TEST_CREATE_01)
        Dictionary::Instance d1 = Dictionary::Create(
            "Очень длинное имя словаря превышающее лимит", 5);

#elif defined(TEST_CREATE_02)
        Dictionary::Instance d1 = Dictionary::Create("Словарь", 10000);

#elif defined(TEST_DICTIONARY)
        Dictionary::Instance d1 = Dictionary::Create("Преподаватели", 10);
        Dictionary::Entry e1 = { 1, "Гладкий" },
            e2 = { 2, "Веялкин" },
            e3 = { 3, "Смелов" },
            e4 = { 4, "Урбанович" },
            e5 = { 5, "Пацей" },
            e6 = { 6, "Гурин" },
            e7 = { 7, "Пасевич" };
        Dictionary::AddEntry(d1, e1);
        Dictionary::AddEntry(d1, e2);
        Dictionary::AddEntry(d1, e3);
        Dictionary::AddEntry(d1, e4);
        Dictionary::AddEntry(d1, e5);
        Dictionary::AddEntry(d1, e6);
        Dictionary::AddEntry(d1, e7);
        Dictionary::Print(d1);

        Dictionary::Instance d2 = Dictionary::Create("Студенты", 10);
        Dictionary::Entry s1 = { 1, "Иванов" },
            s2 = { 2, "Петров" },
            s3 = { 3, "Сидоров" },
            s4 = { 4, "Николаев" },
            s5 = { 5, "Козлов" },
            s6 = { 6, "Морозов" },
            s7 = { 7, "Волков" };
        Dictionary::AddEntry(d2, s1);
        Dictionary::AddEntry(d2, s2);
        Dictionary::AddEntry(d2, s3);
        Dictionary::AddEntry(d2, s4);
        Dictionary::AddEntry(d2, s5);
        Dictionary::AddEntry(d2, s6);
        Dictionary::AddEntry(d2, s7);
        Dictionary::Print(d2);

        Dictionary::Delete(d1);
        Dictionary::Delete(d2);

#else
        Dictionary::Instance d1 = Dictionary::Create("Преподаватели", 5);

        Dictionary::Entry e1 = { 1, "Гладкий" },
            e2 = { 2, "Веялкин" },
            e3 = { 3, "Смелов" },
            e4 = { 4, "Урбанович" };
#if defined(TEST_ADDENTRY_04)
        Dictionary::Entry e5 = { 2, "Пацей" };
#else
        Dictionary::Entry e5 = { 2, "Пацей" };
#endif

        Dictionary::AddEntry(d1, e1);
        Dictionary::AddEntry(d1, e2);
        Dictionary::AddEntry(d1, e3);
        Dictionary::AddEntry(d1, e4);

#if defined(TEST_ADDENTRY_03)
        Dictionary::AddEntry(d1, e5);
        Dictionary::Entry e6 = { 6, "Тест" };
        Dictionary::AddEntry(d1, e6);
#endif

#if defined(TEST_GETENTRY_05)
        Dictionary::Entry ex2 = Dictionary::GetEntry(d1, 40);
#else
        Dictionary::Entry ex2 = Dictionary::GetEntry(d1, 4);
#endif

#if defined(TEST_GETENTRY_06)
        Dictionary::DelEntry(d1, 200);
#else
        Dictionary::DelEntry(d1, 2);
#endif

#if defined(TEST_UPDENTRY_08)
        Dictionary::Entry newentry1 = { 1, "Гурин" };
#else
        Dictionary::Entry newentry1 = { 6, "Гурин" };
#endif

#if defined(TEST_UPDENTRY_07)
        Dictionary::UpdEntry(d1, 300, newentry1);
#else
        Dictionary::UpdEntry(d1, 3, newentry1);
#endif

        Dictionary::Print(d1);

        Dictionary::Instance d2 = Dictionary::Create("Студенты", 5);
        Dictionary::Entry s1 = { 1, "Иванов" },
            s2 = { 2, "Петров" },
            s3 = { 3, "Сидоров" };
        Dictionary::AddEntry(d2, s1);
        Dictionary::AddEntry(d2, s2);
        Dictionary::AddEntry(d2, s3);

        Dictionary::Entry newentry3 = { 3, "Николаев" };
        Dictionary::UpdEntry(d2, 3, newentry3);
        Dictionary::Print(d2);

        Dictionary::Delete(d1);
        Dictionary::Delete(d2);
#endif
    }
    catch (const char* e)
    {
        std::cout << e << std::endl;
    }

    system("pause");
    return 0;
}