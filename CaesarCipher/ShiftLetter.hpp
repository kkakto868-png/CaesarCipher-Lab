#pragma once

// Фрагмент згенеровано мовною моделлю Claude (Anthropic).
// Запит і відповідь дослівно: llm/zapyt.txt, llm/vidpovid.txt.

#include <string>
#include <stdexcept>

// Допустимий діапазон зсуву за умовою запиту.
const int kMinShift = -1000;
const int kMaxShift = 1000;

// Повертає літеру, зсунуту на shift позицій у межах alphabet.
// Якщо літери немає в алфавіті, повертає її без змін.
// Зсув поза межами [kMinShift; kMaxShift] відхиляється винятком std::out_of_range.
inline wchar_t shiftLetter(wchar_t letter, const std::wstring& alphabet, int shift)
{
    // ВИПРАВЛЕНО: модель не перевіряла межі зсуву, тому 1001 і -1001
    // мовчки приймалися, а на INT_MAX вираз pos + shift переповнювався.
    if (shift < kMinShift || shift > kMaxShift)
        throw std::out_of_range("shift is out of range [-1000; 1000]");

    if (alphabet.empty())
        return letter;

    std::size_t pos = alphabet.find(letter);
    if (pos == std::wstring::npos)
        return letter;

    int n = static_cast<int>(alphabet.size());
    // ВИПРАВЛЕНО: зсув зводиться до [0; n) до додавання, переповнення неможливе.
    int newPos = (static_cast<int>(pos) + shift % n) % n;
    if (newPos < 0)
        newPos += n;

    return alphabet[newPos];
}
