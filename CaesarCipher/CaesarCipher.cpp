#include <iostream>
#include <string>
#include <windows.h>

#include "StringCaseConv.hpp"
#include "ShiftLetter.hpp"

// Зсуває одну малу літеру в межах алфавіту alphabet.
// Повертає true, якщо літеру знайдено в алфавіті.
bool shiftInAlphabet(
    wchar_t& ch,
    const std::wstring& alphabet,
    int shift)
{
    std::size_t pos = alphabet.find(ch);

    if (pos == std::wstring::npos)
    {
        return false;
    }

    ch = shiftLetter(ch, alphabet, shift);
    return true;
}

std::wstring caesarTransform(
    const std::wstring& text,
    int uaShift,
    int latinShift)
{
    // Таблиці містять лише малі літери: перехід між регістрами
    // виконує стороння складова StringCaseConv (LICENSES/StringCaseConv-MIT.txt).
    const std::wstring uaLower =
        L"абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";

    const std::wstring laLower =
        L"abcdefghijklmnopqrstuvwxyz";

    std::wstring result;

    for (wchar_t ch : text)
    {
        const std::wstring original(1, ch);
        const std::wstring lower = StringCaseConv::ToStringLower(original);

        wchar_t letter = lower[0];
        const bool isUpper = (letter != ch);

        if (!shiftInAlphabet(letter, uaLower, uaShift) &&
            !shiftInAlphabet(letter, laLower, latinShift))
        {
            result += ch;
            continue;
        }

        if (isUpper)
        {
            result += StringCaseConv::ToStringUpper(std::wstring(1, letter));
        }
        else
        {
            result += letter;
        }
    }

    return result;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::wcout << L"Введіть український текст: ";
    std::wcout.flush();

    std::wcout
        << L"Пробіли та розділові знаки буде збережено.\n";

    std::wstring text;
    std::getline(std::wcin, text);

    if (text.empty())
    {
        std::wcout
            << L"Помилка: текст не може бути порожнім.\n";
        return 1;
    }

    std::wcout
        << L"Введіть зсув для українського алфавіту: ";

    int shift = 0;

    if (!(std::wcin >> shift))
    {
        std::wcin.clear();

        std::wstring rest;
        std::getline(std::wcin, rest);

        std::wcout
            << L"Помилка: зсув має бути цілим числом.\n";

        return 1;
    }

    if (shift == 0 || shift % 33 == 0)
    {
        std::wcout
            << L"Помилка: зсув, кратний довжині "
               L"українського алфавіту (33), "
               L"не змінює текст.\n";

        return 1;
    }

    std::wcout
        << L"Введіть зсув для латинського алфавіту: ";

    int latinShift = 0;

    if (!(std::wcin >> latinShift))
    {
        std::wcout
            << L"Помилка: латинський зсув має бути "
               L"цілим числом.\n";

        return 1;
    }

    if (latinShift == 0 || latinShift % 26 == 0)
    {
        std::wcout
            << L"Помилка: латинський зсув, кратний 26, "
               L"не змінює текст.\n";

        return 1;
    }

    std::wstring result;

    try
    {
        result = caesarTransform(text, shift, latinShift);
    }
    catch (const std::out_of_range&)
    {
        std::wcout
            << L"Помилка: зсув має бути в межах від "
            << kMinShift << L" до " << kMaxShift << L".\n";

        return 1;
    }

    std::wcout << L"Результат: " << result << L"\n";

    std::wcout
        << L"Символи поза алфавітом збережено.\n";

    return 0;
}