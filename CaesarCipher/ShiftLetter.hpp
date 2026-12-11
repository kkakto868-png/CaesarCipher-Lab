#pragma once

// Фрагмент згенеровано мовною моделлю Claude (Anthropic).
// Запит і відповідь дослівно: llm/zapyt.txt, llm/vidpovid.txt.

#include <string>

// Повертає літеру, зсунуту на shift позицій у межах alphabet.
// Якщо літери немає в алфавіті, повертає її без змін.
wchar_t shiftLetter(wchar_t letter, const std::wstring& alphabet, int shift)
{
    if (alphabet.empty())
        return letter;

    std::size_t pos = alphabet.find(letter);
    if (pos == std::wstring::npos)
        return letter;

    int n = static_cast<int>(alphabet.size());
    int newPos = (static_cast<int>(pos) + shift) % n;
    if (newPos < 0)
        newPos += n;

    return alphabet[newPos];
}
