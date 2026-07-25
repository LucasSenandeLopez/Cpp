#pragma once
#include <array>
#include "words.hpp"

constexpr int N_CHARS_IN_WORD = 5;
constexpr int END_CH = N_CHARS_IN_WORD - 1;

constexpr auto ALL_WORDS = get_words_array();
constexpr auto ANSWERS = get_answer_array();


constexpr std::array<int, N_CHARS_IN_WORD> INDICES{0,1,2,3,4};

constexpr int INVALID_IDX = -1;

