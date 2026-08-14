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

    bool is_exact_coincidence(char ch){
        return ch == ALREADY_GUESSED;
    }

    void separate_rounds(){
        std::println("\n===============================================================\n");
    }
}


/// @brief Determines whether the guess is not equal to the answer
/// @return true if at least one character doesn't coincide
bool Wordle::F_is_incorrect_guess(){
 
    word_to_lower(M_guess);

    return M_guess != M_answer;
}

/// @brief Selects a new answer for the game
void Wordle::F_select_new_word(){
    static std::random_device rd;
    M_answer = ANSWERS[rd() % std::ssize(ANSWERS)];
}

/// @brief Restarts the Answer word data structures to accomodate a new game of Wordle
void Wordle::F_restart(){

    this->F_select_new_word();
    //The word has to be copied to an array that counts the characters left to be guessed
    copy_str_to_arr(M_answer, M_left_to_check_in_answer);
    M_guess = "=====";
}

/// @brief Reads from the user a 5-letter word to use as a guess. If the word is in invalid format
/// or is not in the list of letters, another one will be asked for until a correct one is entered
void Wordle::F_read_guess(){

    read_word(M_guess);
    copy_str_to_arr(M_guess, M_left_to_check_in_guess);
}

/// @brief Checks if there are exact coincidences of letters in the answer word and the guess word.
/// If there are, they are marked as such.
/// @param guess_idx //The round in [0, N_ATTEMPTS_ALLOWED) that is being played. This is used to
/// print later one which letters are in an exact coincidence with their position in the amswer word 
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


/// @brief Checks whether there are any letters that are in the word but in the incorrect position.
/// If such letters are present, they are made uppercase
void Wordle::F_check_inexact_coincidences(){


    for (int i_answer = 0; i_answer < N_CHARS_IN_WORD; ++i_answer){
        //Exact coincidences have already been processed in another function
        if (is_exact_coincidence(M_left_to_check_in_answer[i_answer])){
            continue;
        }

        for (int j_guess = 0; j_guess < N_CHARS_IN_WORD; ++j_guess){
            //Exact coincidences have already been processed in another function
            if (is_exact_coincidence(M_left_to_check_in_guess[j_guess])){
                continue;
            }
            //If the letter is in uppercase, then we know it is in the word but if this executes then
            //it is not an exact coincidence. To prevent the same letter from being counted more times
            //than it is present, we go onto the next letter if it has already been processed  
            if (is_upper(M_guess[j_guess])){
                continue;
            }

            //If the letter is in the word we mark is as such by making it uppercase
            if (M_left_to_check_in_guess[j_guess] == M_left_to_check_in_answer[i_answer]){
                M_guess[j_guess] = ch_to_upper(M_guess[j_guess]);
                break;
            }
        }

    }


}

/// @brief Starts a new game of Wordle
void Wordle::play_new_game(){
    this->F_restart();

    int round_idx = 0;
    while (this->F_is_incorrect_guess() and round_idx < N_ALLOWED_ATTEMPTS){

        separate_rounds();
        this->F_read_guess();

        M_exact_coincidences[round_idx].fill(false);

        this->F_check_exact_coincidences(round_idx);
        this->F_check_inexact_coincidences();

        copy_str_to_arr(M_guess, M_guesses[round_idx]);
        //this->F_discard_nonshowing_letters(round_idx);

        this->F_print_guesses(round_idx);
        //this->F_print_remaining_letters(); //uncomment when F_discard_nonshowing_letters is implemented

        ++round_idx;
    }

    if (this->F_is_incorrect_guess()){
        std::println("You lost; better luck next time!\nThe word was: \"{}\"", M_answer);
        exit(EXIT_FAILURE);
    } else {
        std::println("You won; congratulations!");
    }

}

void Wordle::F_print_guesses(int up_to_round_n){

    std::println("\n");
    for (int j_arr = 0; j_arr <= up_to_round_n; ++j_arr){

        for (int i_ch = 0; i_ch < N_CHARS_IN_WORD; ++i_ch){
            if (M_exact_coincidences[j_arr][i_ch]){
                std::print(" ||{}|| ", M_guesses[j_arr][i_ch]);
            } else {
                std::print("   {}   ", M_guesses[j_arr][i_ch]);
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

// TODO: Implement
/*
void Wordle::F_discard_nonshowing_letters(int up_to_round_n){


    if (not letter_in_word){
            this->F_discard_letter(M_left_to_check_in_guess[i_guess]);
        }
}
*/