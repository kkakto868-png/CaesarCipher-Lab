#include <iostream>
#include <string>
#include <sstream>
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

// Перевірка тексту. Повертає порожній рядок, якщо текст коректний,
// інакше — повідомлення про помилку.
std::wstring checkText(const std::wstring& text)
{
    if (text.empty())
    {
        return L"Помилка: текст не може бути порожнім.";
    }

    return L"";
}

// Розбір зсуву з рядка вводу. Повертає false, якщо число не прочитано.
bool parseShift(const std::wstring& input, int& shift)
{
    std::wistringstream stream(input);
    return static_cast<bool>(stream >> shift);
}

std::wstring checkUaShift(const std::wstring& input, int& shift)
{
    if (!parseShift(input, shift))
    {
        return L"Помилка: зсув має бути цілим числом.";
    }

    if (shift == 0 || shift % 33 == 0)
    {
        return L"Помилка: зсув, кратний довжині "
               L"українського алфавіту (33), не змінює текст.";
    }

    return L"";
}

std::wstring checkLatinShift(const std::wstring& input, int& shift)
{
    if (!parseShift(input, shift))
    {
        return L"Помилка: латинський зсув має бути цілим числом.";
    }

    if (shift == 0 || shift % 26 == 0)
    {
        return L"Помилка: латинський зсув, кратний 26, не змінює текст.";
    }

    return L"";
}

std::wstring encryptChecked(const std::wstring& text, int uaShift, int latinShift)
{
    try
    {
        return caesarTransform(text, uaShift, latinShift);
    }
    catch (const std::out_of_range&)
    {
        return L"Помилка: зсув має бути в межах від " +
               std::to_wstring(kMinShift) + L" до " +
               std::to_wstring(kMaxShift) + L".";
    }
}

// Повна обробка без звернення до консолі: три рядки вводу -> рядок виводу.
// Використовується і звичайним запуском, і набором контрольних прикладів.
std::wstring process(
    const std::wstring& text,
    const std::wstring& uaShiftInput,
    const std::wstring& latinShiftInput)
{
    std::wstring error = checkText(text);
    if (!error.empty()) return error;

    int uaShift = 0;
    error = checkUaShift(uaShiftInput, uaShift);
    if (!error.empty()) return error;

    int latinShift = 0;
    error = checkLatinShift(latinShiftInput, latinShift);
    if (!error.empty()) return error;

    return encryptChecked(text, uaShift, latinShift);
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

    std::wstring error = checkText(text);
    if (!error.empty())
    {
        std::wcout << error << L"\n";
        return 1;
    }

    std::wcout << L"Введіть зсув для українського алфавіту: ";

    std::wstring uaShiftInput;
    std::getline(std::wcin, uaShiftInput);

    int uaShift = 0;
    error = checkUaShift(uaShiftInput, uaShift);
    if (!error.empty())
    {
        std::wcout << error << L"\n";
        return 1;
    }

    std::wcout << L"Введіть зсув для латинського алфавіту: ";

    std::wstring latinShiftInput;
    std::getline(std::wcin, latinShiftInput);

    std::wstring result = process(text, uaShiftInput, latinShiftInput);
    if (result.rfind(L"Помилка:", 0) == 0)
    {
        std::wcout << result << L"\n";
        return 1;
    }

    std::wcout << L"Результат: " << result << L"\n";

    std::wcout
        << L"Символи поза алфавітом збережено.\n";

    return 0;
}
