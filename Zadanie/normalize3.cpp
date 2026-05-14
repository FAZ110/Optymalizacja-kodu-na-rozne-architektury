#include "normalize.h"
#include <cctype>

void normalize_v3_inplace(std::string &text)
{
    if (text.empty())
        return;

    // Faza 1: Filtrowanie, małe litery i interpunkcja w miejscu
    size_t write_idx = 0;
    bool last_was_space = false;

    for (size_t read_idx = 0; read_idx < text.length(); ++read_idx)
    {
        char c = text[read_idx];
        if (std::isspace(c))
        {
            if (!last_was_space)
            {
                text[write_idx++] = ' ';
                last_was_space = true;
            }
        }
        else if (c >= 32 && c <= 126)
        {
            if (std::ispunct(c))
                text[write_idx++] = ',';
            else
                text[write_idx++] = std::tolower(c);
            last_was_space = false;
        }
    }
    // Ucięcie stringa do nowej, krótszej długości
    text.resize(write_idx);

    // Usuwanie spacji z przodu i z tyłu
    if (!text.empty() && text.front() == ' ')
        text.erase(0, 1);
    if (!text.empty() && text.back() == ' ')
        text.pop_back();

    // Faza 2: Eliminacja duplikatów słów
    if (text.empty())
        return;
    std::string result;
    result.reserve(text.size()); // prealokacja z V2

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