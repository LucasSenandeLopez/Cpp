#pragma once
#include <string_view>
#include <array>
#include <concepts>
#include <type_traits>
#include <algorithm>
#include <numeric>

template <typename F>
concept scoring_function = requires(F scoring_criterion, std::string_view guess, std::string_view target){
    {F(guess, target)} -> std::convertible_to<int>;    
};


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
template <std::size_t N, scoring_function F>
constexpr auto get_best_guess(std::array<std::string_view, N> const & words, F scoring_criterion){

    int best_score = get_total_score(words, words.front(), scoring_criterion);
    int idx_best = 0;

    for (int i = 1; i < N; ++i){

        int tmp_score = get_total_score(words, words[i], scoring_criterion);
        if (tmp_score > best_score){

            best_score = tmp_score;
            idx_best = i; 
        }
    }

    return [words[idx_best], best_score];
}




