#include "normalize.h"
#include <algorithm>
#include <cctype>

void normalize_v4_algorithms(std::string &text)
{
    if (text.empty())
        return;

    // Faza 1: Transformacja (spacje, małe litery, interpunkcja, usuwanie <32 i >126)
    auto transform_op = [](char c) -> char
    {
        if (std::isspace(c))
            return ' ';
        if (c < 32 || c > 126)
            return '\0'; // Znaki do usunięcia oznaczamy jako '\0'
        if (std::ispunct(c))
            return ',';
        return std::tolower(c);
    };
    std::transform(text.begin(), text.end(), text.begin(), transform_op);

    // Faza 2: Usunięcie znaków '\0' za pomocą idiomu erase-remove
    text.erase(std::remove(text.begin(), text.end(), '\0'), text.end());

    // Faza 3: Usunięcie wielokrotnych spacji za pomocą std::unique
    auto space_op = [](char l, char r)
    { return l == ' ' && r == ' '; };
    text.erase(std::unique(text.begin(), text.end(), space_op), text.end());

    // Opcjonalne czyszczenie skrajnych spacji
    if (!text.empty() && text.front() == ' ')
        text.erase(0, 1);
    if (!text.empty() && text.back() == ' ')
        text.pop_back();

    // Faza 4: Eliminacja zduplikowanych słów
    if (text.empty())
        return;
    std::string result;
    result.reserve(text.size());

    size_t start = 0;
    std::string prev_word = "";

    while (start < text.length())
    {
        size_t end = text.find(' ', start);
        if (end == std::string::npos)
            end = text.length();

        std::string current_word = text.substr(start, end - start);
        if (current_word != prev_word)
        {
            if (!result.empty())
                result += ' ';
            result += current_word;
            prev_word = current_word;
        }
        start = end + 1;
    }
    text = std::move(result);
}