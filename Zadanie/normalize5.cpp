#include "normalize.h"
#include <cstring>
#include <cctype>

void normalize_v5_bare_metal(char *text, size_t length)
{
    if (!text || length == 0)
        return;

    char *write_ptr = text;
    char *read_ptr = text;
    bool last_was_space = true;

    // Faza 1: Filtrowanie i małe litery w jednym przebiegu wskaźnika
    while (*read_ptr != '\0')
    {
        char c = *read_ptr;
        if (isspace(c))
        {
            if (!last_was_space)
            {
                *write_ptr++ = ' ';
                last_was_space = true;
            }
        }
        else if (c >= 32 && c <= 126)
        {
            if (ispunct(c))
                *write_ptr++ = ',';
            else
                *write_ptr++ = tolower(c);
            last_was_space = false;
        }
        read_ptr++;
    }

    // Obcięcie ewentualnej spacji na końcu i wstawienie znaku końca stringa
    if (write_ptr > text && *(write_ptr - 1) == ' ')
        write_ptr--;
    *write_ptr = '\0';

    // Faza 2: Eliminacja duplikatów za pomocą memmove
    char *final_write = text;
    char *current_word = text;
    char *prev_word_start = nullptr;
    size_t prev_word_len = 0;

    while (*current_word != '\0')
    {
        char *word_end = strchr(current_word, ' ');
        if (!word_end)
            word_end = current_word + strlen(current_word);

        size_t word_len = word_end - current_word;
        bool is_duplicate = false;

        if (prev_word_start && word_len == prev_word_len)
        {
            if (strncmp(current_word, prev_word_start, word_len) == 0)
            {
                is_duplicate = true;
            }
        }

        if (!is_duplicate)
        {
            if (final_write != text)
                *final_write++ = ' ';
            prev_word_start = final_write;
            prev_word_len = word_len;

            memmove(final_write, current_word, word_len);
            final_write += word_len;
        }

        if (*word_end == '\0')
            break;
        current_word = word_end + 1;
    }
    *final_write = '\0';
}