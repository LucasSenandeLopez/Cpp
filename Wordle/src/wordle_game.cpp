#include <random>
#include <print>
#include <ranges>
#include <algorithm>
#include "wordle_game.hpp"
#include "word_processing.hpp"
#include "constants.hpp"

namespace{

    /// @brief Copies a string to an array of characters; assumes the string's length is not larger
    /// than the array length 
    /// @param str : String to be copied
    /// @param arr : Array where the data will be copied to 
    void copy_str_to_arr(std::string const & str, std::array<char, N_CHARS_IN_WORD> & arr){
        for (int i = 0; i < N_CHARS_IN_WORD; ++i){
            arr.at(i) = str.at(i);
        }
    }

    /// @brief Copies a string_view to an array of characters; assumes the string's length is not larger
    /// than the array length 
    /// @param str : string_view to be copied
    /// @param arr : Array where the data will be copied to
    void copy_str_to_arr(std::string_view const & str, std::array<char, N_CHARS_IN_WORD> & arr){
        for (int i = 0; i < N_CHARS_IN_WORD; ++i){
            arr.at(i) = str.at(i);
        }
    }

    /// @brief Determines whether the character has been guessed in the right location
    /// @param ch : The letter to see if it is correctly placed 
    /// @return "true" if the character has been correctly placed. "false" otherwise
    bool is_exact_coincidence(char ch){
        return ch == ALREADY_GUESSED;
    }

    /// @brief Prints a line in the console to separate rounds of the game
    void separate_rounds(){
        std::println("===============================================================");
    }
}

/// @brief Constructs the Wordle game class by allocating the necessary memory on its
/// head allocating data structures
Wordle::Wordle(){
    M_used_letters.reserve(N_CHARS_IN_WORD*N_ALLOWED_ATTEMPTS);
    M_letters_left_to_use.reserve(26); // Letters left to use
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

    //If we restart the game, no letters have yet been used
    M_letters_left_to_use.assign_range(ENGLISH_ALPHABET);
    M_used_letters.resize(0);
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
game_result_t Wordle::play_new_game(){
    this->F_restart();

    int round_idx = 0;
    while (this->F_is_incorrect_guess() and round_idx < N_ALLOWED_ATTEMPTS){

        separate_rounds();
        this->F_read_guess();

        M_exact_coincidences[round_idx].fill(false);

        this->F_check_exact_coincidences(round_idx);
        this->F_check_inexact_coincidences();

        copy_str_to_arr(M_guess, M_guesses[round_idx]);
        this->F_push_used_letters();
        this->F_update_remaining_letters();

        this->F_print_guesses(round_idx);
        this->F_print_used_and_unused_letters(); //uncomment when F_discard_nonshowing_letters is implemented

        ++round_idx;
    }

    if (this->F_is_incorrect_guess()){
        std::println("You lost; better luck next time!\nThe word was: \"{}\"", M_answer);
        return game_result_t::game_lost;
    } else {
        std::println("You won; congratulations!");
        return game_result_t::game_won;
    }

}

/// @brief Prints in the console the guesses the player has been taken up to the nth round
/// @param up_to_round_n: The round in [0,1,... N_ALLOWED_ATTEMPS)
void Wordle::F_print_guesses(int up_to_round_n){

    std::println("\n");
    for (int j_arr = 0; j_arr <= up_to_round_n; ++j_arr){

        for (int i_ch = 0; i_ch < N_CHARS_IN_WORD; ++i_ch){
            if (M_exact_coincidences[j_arr][i_ch]){
                std::print(" ||{}|| ", M_guesses[j_arr][i_ch]);
            } else {
                //if the letter is in the word, we surround it with '*'
                char fill_char = is_upper(M_guesses[j_arr][i_ch]) ? '*' : ' ';
                std::print("  {}{}{}  ",fill_char, M_guesses[j_arr][i_ch], fill_char);
            }
        }
        std::println("");
    }
    
}

/// @brief Prints the letters that have already been used and the ones that have not.
/// If the letter has been correctly placed then it is printed inside vertical bars (e.g: ||A||)
void Wordle::F_print_used_and_unused_letters(){
    int i = 0;
    std::println("\nThe following letters show up in the word: ");

    while (is_upper(M_used_letters[i]) and i < M_used_letters.size()){
        std::print(" {} ", M_used_letters[i]);
        ++i;
    }

    std::println("\nThe following letters DO NOT show up in the word: ");

    while (i < M_used_letters.size()){
        std::print(" {} ", M_used_letters[i]);
        ++i;
    }

    std::println("\nThe following letters have not yet been used: ");

    for (auto ch : std::views::filter(M_letters_left_to_use, 
                        [](char ch){return ch != ALREADY_USED;}) )
    {
        std::print(" {} ", ch);
        
    }

    std::println("");
}

/// @brief Sends the letters that have already been used into the vector that registers them
void Wordle::F_push_used_letters(){

    M_used_letters.append_range(M_guess);

    // This prevents repeated guesses from being sent
    std::ranges::sort(M_used_letters);
    auto last = std::unique(M_used_letters.begin(), M_used_letters.end());
    M_used_letters.erase(last, M_used_letters.end());
}

/// @brief Updates the vector that registers the letters left to be used 
void Wordle::F_update_remaining_letters(){

    for (char ch : M_guess){

        //When printed, the character equal to ALREADY_USED will be ignored
        int pos = ch_to_lower(ch) - 97;
        M_letters_left_to_use[pos] = ALREADY_USED;
    }
}