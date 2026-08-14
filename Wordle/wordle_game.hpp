#pragma once
#include <array>
#include <string>
#include <string_view>
#include <vector>
#include "constants.hpp"

using guess_arr_t = std::array<std::array<char, N_CHARS_IN_WORD>, N_ALLOWED_ATTEMPTS>;
using exact_arr_t = std::array<std::array<bool, N_CHARS_IN_WORD>, N_ALLOWED_ATTEMPTS>;

class Wordle{



    guess_arr_t M_guesses;
    exact_arr_t M_exact_coincidences;

    std::string M_guess;
    std::string_view M_answer;

    std::array<bool, std::ssize(ENGLISH_ALPHABET)> M_eliminated_letters;
    std::array<char, N_CHARS_IN_WORD> M_left_to_check_in_answer;
    std::array<char, N_CHARS_IN_WORD> M_left_to_check_in_guess;


    
    void F_select_new_word();
    void F_check_exact_coincidences(int guess_idx);
    void F_check_inexact_coincidences();
    void F_restart();
    void F_read_guess();
    bool F_is_incorrect_guess();
    void F_print_guesses(int up_to_round_n);
    void F_print_remaining_letters();
    void F_discard_nonshowing_letters(int up_to_round_n);
    void F_discard_letter(char letter);


public:

    
    void play_new_game();
};

