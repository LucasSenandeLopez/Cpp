#include "words.hpp"
#include "constants.hpp"


extern constinit const std::array<std::string_view, N_WORDS> ALL_WORDS = get_words_array();
extern constinit const std::array<std::string_view, N_ANSWERS> ANSWERS = get_answer_array();