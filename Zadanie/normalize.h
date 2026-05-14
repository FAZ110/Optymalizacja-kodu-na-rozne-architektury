#pragma once
#include <string>

std::string normalize_v1_base(const std::string &input);     // z normalize1.cpp
std::string normalize_v2_prealloc(const std::string &input); // z normalize2.cpp
void normalize_v3_inplace(std::string &text);                // z normalize3.cpp
void normalize_v4_algorithms(std::string &text);             // z normalize4.cpp
void normalize_v5_bare_metal(char *text, size_t length);     // z normalize5.cpp
std::string normalize_v6_parallel(const std::string &input); // z normalize6.cpp