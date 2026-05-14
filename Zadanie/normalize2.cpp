#include "normalize.h"
#include <cctype>
#include <sstream>

std::string normalize_v2_prealloc(const std::string &input)
{
    std::string step1;
    step1.reserve(input.size()); // prealokacja

    for (char c : input)
    {
        if (std::isspace(c))
        {
            step1 += ' ';
        }
        else if (c >= 32 && c <= 126)
        {
            if (std::ispunct(c))
                step1 += ',';
            else
                step1 += std::tolower(c);
        }
    }

    std::string step2;
    step2.reserve(step1.size()); // prealokacja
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

    std::string result;
    result.reserve(step2.size()); // prealokacja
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