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



void show_best_initial_guesses();
void get_guess_score();
//using ftype = decltype(get_score_basic);
