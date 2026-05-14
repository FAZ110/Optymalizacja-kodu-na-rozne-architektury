#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include "normalize.h"

std::string normalize_v1_base(const std::string &input)
{
    std::string step1;
    // Krok 1, 3, 4: białe znaki, niedrukowalne, małe litery, interpunkcja
    for (char c : input)
    {
        if (std::isspace(c))
        {
            step1 += ' ';
        }
        else if (c >= 32 && c <= 126)
        {
            if (std::ispunct(c))
            {
                step1 += ',';
            }
            else
            {
                step1 += std::tolower(c);
            }
        }
    }

    // Krok 2: Zamiana sekwencji spacji na pojedynczą spację
    std::string step2;
    bool last_was_space = false;
    for (char c : step1)
    {
        if (c == ' ')
        {
            if (!last_was_space)
            {
                step2 += c;
                last_was_space = true;
            }
        }
        else
        {
            step2 += c;
            last_was_space = false;
        }
    }

    // Krok 5: Eliminacja duplikatów wyrazów występujących po sobie
    std::string result;
    std::stringstream ss(step2);
    std::string word, prev_word;

    bool first = true;
    while (ss >> word)
    {
        if (word != prev_word)
        {
            if (!first)
                result += " ";
            result += word;
            prev_word = word;
            first = false;
        }
    }

    return result;
}