#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <windows.h>
#include <fcntl.h>
#include <io.h>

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

// Розбір зсуву з рядка вводу. Повертає false, якщо рядок не є цілим числом
// повністю: «3а», «3 4» чи «abc» відхиляються, а не читаються частково.
bool parseShift(const std::wstring& input, int& shift)
{
    std::wistringstream stream(input);

    if (!(stream >> shift))
    {
        return false;
    }

    stream >> std::ws;
    return stream.eof();
}

std::wstring checkUaShift(const std::wstring& input, int& shift)
{
    if (!parseShift(input, shift))
    {
        return L"Помилка: зсув має бути цілим числом.";
    }

    if (shift == 0)
    {
        return L"Помилка: зсув 0 не змінює текст.";
    }

    if (shift % 33 == 0)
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

    if (shift == 0)
    {
        return L"Помилка: латинський зсув 0 не змінює текст.";
    }

    if (shift % 26 == 0)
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

// ===================== Набір контрольних прикладів =====================
// Очікувані виходи обчислено вручну до запуску програми.
// Запуск: CaesarCipher.exe --test

struct TestCase
{
    std::wstring text;        // текст
    std::wstring uaShift;     // зсув для українського алфавіту
    std::wstring latinShift;  // зсув для латинського алфавіту
    std::wstring expected;    // очікуваний вихід
};

int runTests()
{
    const std::vector<TestCase> cases = {
        // 1. звичайний вхід
        { L"Привіт, World!", L"3", L"5", L"Туйдкх, Btwqi!" },
        // 2. зсув нуль (обов’язковий за варіантом)
        { L"Привіт", L"0", L"5", L"Помилка: зсув 0 не змінює текст." },
        // 3. зсув, більший за довжину алфавіту (обов’язковий): 35 = 33 + 2
        { L"абв", L"35", L"1", L"вгґ" },
        // 4. рядок із цифрами й розділовими знаками (обов’язковий)
        { L"Рік 2026: так!", L"1", L"1", L"Сїл 2026: убл!" },
        // 5. порожній вхід
        { L"", L"3", L"5", L"Помилка: текст не може бути порожнім." },
        // 6. некоректний вхід: нечисловий зсув (помилкова дія демонстрації)
        { L"Привіт", L"3а", L"5", L"Помилка: зсув має бути цілим числом." },
        // 7. межове значення: зсув, що дорівнює довжині алфавіту
        { L"Абетка", L"33", L"5",
          L"Помилка: зсув, кратний довжині українського алфавіту (33), не змінює текст." },
        // 8. від’ємний зсув із переходом через початок алфавіту
        { L"Абв", L"-1", L"1", L"Яаб" },
        // 9. зсув на одиницю більший за верхню межу
        { L"Привіт", L"1001", L"5", L"Помилка: зсув має бути в межах від -1000 до 1000." },
    };

    int passed = 0;

    for (const TestCase& c : cases)
    {
        const std::wstring actual = process(c.text, c.uaShift, c.latinShift);
        const bool ok = (actual == c.expected);

        if (ok) passed++;

        std::wcout << (ok ? L"ЗБІГ    " : L"ПОМИЛКА ")
                   << L"вхід «" << c.text << L"», зсуви " << c.uaShift
                   << L" / " << c.latinShift
                   << L" очікується «" << c.expected
                   << L"» фактично «" << actual << L"»\n";
    }

    std::wcout << L"Пройшло " << passed << L" з " << cases.size() << L"\n";

    return static_cast<int>(cases.size()) - passed;
}

int main(int argc, char* argv[])
{
    // Консоль Windows отримує й видає текст у UTF-16, тому
    // кирилиця вводиться й виводиться без знаків питання.
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    if (argc > 1 && std::string(argv[1]) == "--test")
    {
        return runTests();
    }

    std::wcout
        << L"Шифр Цезаря. Пробіли, цифри та розділові знаки буде збережено.\n";

    std::wcout << L"Введіть український текст: ";
    std::wcout.flush();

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
