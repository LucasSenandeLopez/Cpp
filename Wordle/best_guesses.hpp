#pragma once
#include <string_view>
#include <array>
#include <concepts>
#include <type_traits>
#include <algorithm>
#include <numeric>
#include <tuple>
#include <functional>
#include "constants.hpp"


template <typename F>
concept scoring_function = requires(F scoring_criterion, std::string_view guess, std::string_view target){
    {std::invoke(scoring_criterion, guess, target)} -> std::convertible_to<int>;    
};

//Gets the total score obtained for a single guess word
template <std::size_t N, scoring_function F>
constexpr int get_total_score(std::array<std::string_view, N> const & words,
                    std::string_view target, F scoring_criterion){

    int sum = 0;

    for (std::string_view word : words){
        sum += scoring_criterion(word, target);
    }

    return sum;
}




//Obtains the word that forms the best guess according to a given scoring criterion function
template <scoring_function F, std::size_t N, std::size_t K >
constexpr std::tuple<std::string_view, int> get_best_guess(std::array<std::string_view, N> const & guess_words, 
                                                            std::array<std::string_view, K> const & result_words,
                                                            F scoring_criterion){

    int best_score = get_total_score(result_words, guess_words.front(), scoring_criterion);
    int idx_best = 0;

    for (int i = 1; i < N; ++i){

        int tmp_score = get_total_score(result_words, guess_words[i], scoring_criterion);
        if (tmp_score > best_score){

            best_score = tmp_score;
            idx_best = i; 
        }
    }

    return {(guess_words[idx_best]), best_score};
}



/// @brief Assigns a score of 5 for every exact character match and a score of 2 for every 
/// character found in the word but not in the exact position
/// @param target: The target
/// @param guess: The string entered as a guess for the target 
/// @return The score that was obtained
constexpr int get_score_basic(std::string_view target, std::string_view guess){

    std::array<int, N_CHARS_IN_WORD> indices_target = INDICES;
    std::array<int, N_CHARS_IN_WORD> indices_guess = INDICES;


    int num_exact_matches = 0;
    int num_letter_in_word = 0;

    //We first iterate to remove the indices corresponding to exact matches
    for (int i = 0; i < N_CHARS_IN_WORD; ++i){

        if (target[i] == guess[i]){
            ++num_exact_matches;
            indices_guess[i] = INVALID_IDX;
            indices_target[i] = INVALID_IDX;
        }
    }

    //For the remaining guess characters we check if they coincide with any target character 
    for (int i_guess = 0; i_guess < N_CHARS_IN_WORD; ++i_guess){
        if (indices_guess[i_guess] == INVALID_IDX){
            continue;
        }

        for (int i_target = 0; i_target < N_CHARS_IN_WORD; ++i_target){
            if (indices_guess[i_target] == INVALID_IDX){
                continue;
            }

            num_letter_in_word += (indices_guess[i_guess] == indices_target[i_target]);
        }
    }

    return 5*num_exact_matches + 2*num_letter_in_word;
}


using ftype = decltype(get_score_basic);
