#pragma once
#include <array>
#include <string_view>

constexpr int N_CHARS_IN_WORD = 5;
constexpr int END_CH = N_CHARS_IN_WORD - 1;
constexpr int N_ALLOWED_ATTEMPTS = 6;
constexpr int N_WORDS = 12972;
constexpr int N_ANSWERS = 2315;


extern constinit const std::array<std::string_view, N_WORDS> ALL_WORDS;
extern constinit const std::array<std::string_view, N_ANSWERS> ANSWERS;


constexpr std::array<int, N_CHARS_IN_WORD> INDICES{0,1,2,3,4};

constexpr int INVALID_IDX = -1;
constexpr char ALREADY_GUESSED = '*';
constexpr char ALREADY_USED = '-';




constexpr auto ENGLISH_ALPHABET = std::to_array<char>({'a','b','c','d','e','f','g','h','i','j','k',
                                                       'l','m','n','o','p','q','r','s','t','u','v',
                                                       'w','x','y','z'});