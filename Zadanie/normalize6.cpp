#include "normalize.h"
#include <vector>
#include <omp.h>
#include <cctype>

std::string normalize_v6_parallel(const std::string &input)
{
    if (input.empty())
        return "";

    int num_threads = omp_get_max_threads();
    std::vector<std::string> chunks(num_threads);

    // Podział na chunki z dbałością o to, aby nie przeciąć słowa w połowie
    size_t chunk_size = input.size() / num_threads;
    std::vector<size_t> boundaries;
    boundaries.push_back(0);

    for (int i = 1; i < num_threads; ++i)
    {
        size_t split_pos = i * chunk_size;
        while (split_pos < input.size() && !std::isspace(input[split_pos]))
        {
            split_pos++;
        }
        boundaries.push_back(split_pos);
    }
    boundaries.push_back(input.size());

    // Wycięcie fragmentów
    for (int i = 0; i < num_threads; ++i)
    {
        chunks[i] = input.substr(boundaries[i], boundaries[i + 1] - boundaries[i]);
    }

// Przetwarzanie równoległe każdego fragmentu
#pragma omp parallel for
    for (int i = 0; i < num_threads; ++i)
    {
        normalize_v4_algorithms(chunks[i]);
    }

    // Scalanie z uwzględnieniem duplikatów na granicach chunków
    std::string result;
    result.reserve(input.size());
    std::string prev_word = "";

    for (const auto &chunk : chunks)
    {
        if (chunk.empty())
            continue;

        size_t start = 0;
        while (start < chunk.length())
        {
            size_t end = chunk.find(' ', start);
            if (end == std::string::npos)
                end = chunk.length();

            std::string word = chunk.substr(start, end - start);
            if (word != prev_word)
            {
                if (!result.empty())
                    result += " ";
                result += word;
                prev_word = word;
            }
            start = end + 1;
        }
    }
    return result;
}