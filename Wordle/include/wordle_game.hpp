//This file contains the class definition of the data structure that will contain the wordle game.
//A class is chosen because of the large number of interdependent components

#pragma once
#include <array>
#include <string>
#include <string_view>
#include <vector>
#include "constants.hpp"

using guess_arr_t = std::array<std::array<char, N_CHARS_IN_WORD>, N_ALLOWED_ATTEMPTS>;
using exact_arr_t = std::array<std::array<bool, N_CHARS_IN_WORD>, N_ALLOWED_ATTEMPTS>;

enum class game_result_t{game_won, game_lost};

class Wordle{

    guess_arr_t M_guesses;
    exact_arr_t M_exact_coincidences;

    std::string M_guess;
    std::string_view M_answer;

    std::vector<char> M_used_letters;
    std::vector<char> M_letters_left_to_use;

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
    void F_push_used_letters();
    void F_update_remaining_letters();
    void F_print_used_and_unused_letters();
    

public:

    Wordle();
    game_result_t play_new_game();
};

