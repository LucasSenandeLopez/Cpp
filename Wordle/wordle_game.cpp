#include <random>
#include <print>
#include <ranges>
#include "wordle_game.hpp"
#include "word_processing.hpp"
#include "constants.hpp"

namespace{

    void copy_str_to_arr(std::string const & str, std::array<char, N_CHARS_IN_WORD> & arr){
        for (int i = 0; i < N_CHARS_IN_WORD; ++i){
            arr.at(i) = str.at(i);
        }
    }
    void copy_str_to_arr(std::string_view const & str, std::array<char, N_CHARS_IN_WORD> & arr){
        for (int i = 0; i < N_CHARS_IN_WORD; ++i){
            arr.at(i) = str.at(i);
        }
    }

}


/// @brief Determines whether there are characters left to guess in the word
/// @return true if at least one character is not equal to the "ALREADY GUESSED" characters
bool Wordle::F_characters_left_to_guess_in_answer(){
 //If equal to 0 then all characters have been guessed
    for (char ch : M_left_to_check_in_answer){
        if (ch != ALREADY_GUESSED){
            return true;
        }
    }
    return false;
}

/// @brief Selects a new answer for the game
void Wordle::F_select_new_word(){
    static std::random_device rd;
    M_answer = ANSWERS[rd()];
}

/// @brief Restarts the Answer word data structures to accomodate a new game of Wordle
void Wordle::F_restart(){

    this->F_select_new_word();
    copy_str_to_arr(M_answer, M_left_to_check_in_answer);
    
}

void Wordle::F_read_guess(){

    std::println("Enter a {} character word:\n", N_CHARS_IN_WORD);
    read_word(M_guess);
    copy_str_to_arr(M_guess, M_left_to_check_in_guess);
}

void Wordle::F_check_exact_coincidences(int guess_idx){

    for (int i = 0; i < N_CHARS_IN_WORD; ++i){

        if (M_guess[i] == M_answer[i]){
            M_left_to_check_in_answer[i] = ALREADY_GUESSED;
            M_left_to_check_in_guess[i] = ALREADY_GUESSED;
            M_guess[i] = ch_to_upper(M_guess[i]);
            M_exact_coincidences[guess_idx][i] = true;
        }
    }
}


void Wordle::F_check_inexact_coincidences(){

    for (int i_guess = 0; i_guess < N_CHARS_IN_WORD; ++i_guess){
        //If we already know the location of one, there is no need to check again
        if (M_left_to_check_in_guess[i_guess] == ALREADY_GUESSED){
            continue;
        }

        bool letter_in_word = false;

        //There's a bug!: if the same letter is in the guess twice
        //that is not accounted for
        for (int j_answer = 0; j_answer < N_CHARS_IN_WORD; ++j_answer){
            if (M_left_to_check_in_answer[j_answer] == ALREADY_GUESSED){
                continue;
            }

            if (M_left_to_check_in_guess[i_guess] == M_left_to_check_in_answer[j_answer]){
                M_guess[i_guess] = ch_to_upper(M_guess[i_guess]);
                letter_in_word = true;
                break;
            }

        }

        if (not letter_in_word){
            this->F_discard_letter(M_left_to_check_in_guess[i_guess]);
        }
    }


}


void Wordle::play_new_game(){
    this->F_restart();

    int round_idx = 0;
    while (this->F_characters_left_to_guess_in_answer() and round_idx < N_ALLOWED_ATTEMPTS){
        

        this->F_read_guess();

        M_exact_coincidences[round_idx].fill(false);
        copy_str_to_arr(M_guess, M_guesses[round_idx]);
        this->F_check_exact_coincidences(round_idx);
        this->F_check_inexact_coincidences();
        this->F_print_guesses(round_idx);

        ++round_idx;
    }

}

void Wordle::F_print_guesses(int up_to_round_n){

    for (int j_arr = 0; j_arr <= up_to_round_n; ++j_arr){

        for (int i_ch = 0; i_ch < N_CHARS_IN_WORD; ++i_ch){
            if (M_exact_coincidences[j_arr][i_ch]){
                std::print("||{}|| ", M_guesses[j_arr][i_ch]);
            } else {
                std::print("{} ", M_guesses[j_arr][i_ch]);
            }
        }
        std::println("");
    }
    
}

void Wordle::F_print_remaining_letters(){
    std::println("\nThe following letters have not been discarded: ");
    for (int i = 0; i < std::ssize(ENGLISH_ALPHABET); ++i){
        if (not M_eliminated_letters[i]){
            std::print("{}", ENGLISH_ALPHABET[i]);
        }
    }
    std::println("");
}

void Wordle::F_discard_letter(char letter){
    auto pos = std::ranges::find(ENGLISH_ALPHABET, letter) - ENGLISH_ALPHABET.begin();
    M_eliminated_letters[pos] = true;
}