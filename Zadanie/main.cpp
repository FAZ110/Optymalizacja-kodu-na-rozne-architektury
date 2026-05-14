#include <iostream>
#include <string>
#include <chrono>
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "normalize.h"

template <typename Func, typename... Args>
void run_test(const std::string &name, const std::string &expected_output, Func func, Args &&...args)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::string result = func(std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << std::left << std::setw(28) << name;
    if (result == expected_output)
    {
        std::cout << "[OK]   Czas: " << std::fixed << std::setprecision(2) << elapsed.count() << " ms\n";
    }
    else
    {
        std::cout << "[BŁĄD] Wynik różni się od wzorca!\n";
    }
}

template <typename Func>
void run_test_inplace(const std::string &name, const std::string &expected_output, const std::string &input_data, Func func)
{
    std::string data_copy = input_data;
    auto start = std::chrono::high_resolution_clock::now();
    func(data_copy);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    std::cout << std::left << std::setw(28) << name;

    if (data_copy == expected_output)
    {
        std::cout << "[OK]   Czas: " << std::fixed << std::setprecision(2) << elapsed.count() << " ms\n";
    }
    else
    {
        std::cout << "[BŁĄD] Wynik różni się od wzorca!\n";
    }
}

void run_test_baremetal(const std::string &name, const std::string &expected_output, const std::string &input_data)
{
    std::vector<char> buffer(input_data.begin(), input_data.end());
    buffer.push_back('\0');

    auto start = std::chrono::high_resolution_clock::now();
    normalize_v5_bare_metal(buffer.data(), buffer.size() - 1);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    std::cout << std::left << std::setw(28) << name;

    std::string result(buffer.data());
    if (result == expected_output)
    {
        std::cout << "[OK]   Czas: " << std::fixed << std::setprecision(2) << elapsed.count() << " ms\n";
    }
    else
    {
        std::cout << "[BŁĄD] Wynik różni się od wzorca!\n";
    }
}

// GENERATORY DANYCH

std::string generate_test_data(size_t target_size_mb)
{
    const std::string sample = "To jest testowe   \t  zdanie \n z   wieloma !@#$ znakami... testowe testowe \t oraz spacjami.\n";
    size_t target_bytes = target_size_mb * 1024 * 1024;
    std::string result;
    result.reserve(target_bytes);

    std::cout << "Powielanie sztucznego zdania do ok. " << target_size_mb << " MB...\n";
    while (result.size() < target_bytes)
    {
        result += sample;
    }
    return result;
}

std::string load_and_scale_file(const std::string &filename, size_t target_size_mb)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "[BŁĄD] Nie udało się otworzyć pliku: " << filename << "\n";
        exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string base_text = buffer.str();
    file.close();

    std::cout << "Wczytano oryginalny plik. Rozmiar bazy: " << base_text.size() / 1024.0 << " KB\n";
    size_t target_bytes = target_size_mb * 1024 * 1024;
    std::string result;
    result.reserve(target_bytes + base_text.size());

    std::cout << "Powielanie tekstu z pliku do ok. " << target_size_mb << " MB...\n";
    while (result.size() < target_bytes)
    {
        result += base_text;
    }
    return result;
}

int main()
{
    std::cout << "=== BENCHMARK OPTYMALIZACJI KODU (6 WERSJI) ===\n";
    std::cout << "1. Sztuczne, zapetlone zdanie\n";
    std::cout << "2. Prawdziwy tekst z pliku (np. alice.txt)\n";
    std::cout << "Wybierz (1 lub 2): ";

    int choice;
    std::cin >> choice;

    std::cout << "\nPodaj rozmiar danych docelowych w MB (np. 10 lub 100): ";
    size_t target_mb;
    std::cin >> target_mb;

    std::string test_data;
    if (choice == 1)
    {
        test_data = generate_test_data(target_mb);
    }
    else if (choice == 2)
    {
        std::cout << "Podaj dokladna nazwe pliku: ";
        std::string filename;
        std::cin >> filename;
        test_data = load_and_scale_file(filename, target_mb);
    }
    else
    {
        return 1;
    }

    std::cout << "Ostateczny rozmiar danych: " << test_data.size() / (1024.0 * 1024.0) << " MB\n\n";

    // OBLICZANIE WZORCA
    std::cout << "Generowanie wzorca (uruchamianie wersji bazowej)...\n";
    auto start = std::chrono::high_resolution_clock::now();
    std::string expected_result = normalize_v1_base(test_data);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed_base = end - start;

    std::cout << std::left << std::setw(28) << "V1 (Base)";
    std::cout << "[OK]   Czas: " << std::fixed << std::setprecision(2) << elapsed_base.count() << " ms\n\n";

    // TESTY ZOPTYMALIZOWANYCH WERSJI
    std::cout << "--- Rozpoczecie testow optymalizacji ---\n";
    run_test("V2 (Preallocation)", expected_result, normalize_v2_prealloc, test_data);
    run_test_inplace("V3 (In-place manual)", expected_result, test_data, normalize_v3_inplace);
    run_test_inplace("V4 (Algorithms STL)", expected_result, test_data, normalize_v4_algorithms);
    run_test_baremetal("V5 (Bare-metal)", expected_result, test_data);
    run_test("V6 (Parallel)", expected_result, normalize_v6_parallel, test_data);

    std::cout << "\nTesty zakonczone pomyslnie!\n";
    return 0;
}