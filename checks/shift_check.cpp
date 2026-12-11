// Перевірка згенерованого фрагмента shiftLetter на граничних значеннях.
// Очікувані значення обчислено вручну ДО запуску.
// Збирання: g++ -std=c++17 checks/shift_check.cpp -o shift_check
//       або cl /std:c++17 /utf-8 /EHsc checks\shift_check.cpp

#include <iostream>
#include <string>
#include <climits>
#include <stdexcept>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#else
#include <clocale>
#endif

#include "../CaesarCipher/ShiftLetter.hpp"

struct Case
{
    const wchar_t* description;
    wchar_t letter;
    std::wstring alphabet;
    int shift;
    std::wstring expected;   // одна літера або слово "помилка"
};

int main()
{
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
#else
    std::setlocale(LC_ALL, "C.UTF-8");
#endif

    const std::wstring ua = L"абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";

    const Case cases[] = {
        { L"порожній алфавіт",          L'а', L"", 3,           L"а" },
        { L"нульовий зсув",             L'а', ua,  0,           L"а" },
        { L"від’ємний зсув",            L'а', ua,  -1,          L"я" },
        { L"алфавіт з однієї літери",   L'а', L"а", 5,          L"а" },
        { L"найбільший зсув 1000",      L'а', ua,  1000,        L"и" },
        { L"найменший зсув -1000",      L'а', ua,  -1000,       L"у" },
        { L"на одиницю більше: 1001",   L'а', ua,  1001,        L"помилка" },
        { L"на одиницю менше: -1001",   L'а', ua,  -1001,       L"помилка" },
        { L"зсув INT_MAX",              L'я', ua,  INT_MAX,     L"помилка" },
        { L"літера поза алфавітом",     L'5', ua,  3,           L"5" },
    };

    int passed = 0;
    int total = 0;

    for (const Case& c : cases)
    {
        std::wstring actual;
        try
        {
            actual = std::wstring(1, shiftLetter(c.letter, c.alphabet, c.shift));
        }
        catch (const std::exception&)
        {
            actual = L"помилка";
        }

        const bool ok = (actual == c.expected);
        passed += ok ? 1 : 0;
        ++total;

        std::wcout << (ok ? L"ЗБІГ        " : L"РОЗБІЖНІСТЬ ")
                   << c.description
                   << L": літера «" << c.letter << L"», зсув " << c.shift
                   << L" → очікується «" << c.expected
                   << L"», фактично «" << actual << L"»\n";
    }

    std::wcout << L"Пройшло " << passed << L" з " << total << L"\n";
    return total - passed;
}
