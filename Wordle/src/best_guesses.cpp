#include "best_guesses.hpp"
#include "constants.hpp"
#include <print>
#include <string>
#include <iostream>
#include <boost/algorithm/string.hpp>




namespace{

template <typename F>
concept score_converter = requires(F scoring_criterion, int exact, int in_word){
    {std::invoke(scoring_criterion, exact, in_word)} -> std::convertible_to<int>;    
};



constexpr int constant_converter(int exact, int in_word){
    return 3*exact + 2*in_word;
}

int scaled_converter(int exact, int in_word)
{
    int n = exact + in_word;

    switch (n)
    {
    case 0:
        return 0;
        break;
    case 1:
        return 1;
        break;
    case 2:
        return 3;
        break;
    case 3:
        return 6;
        break;
    case 4:
        return 10;
        break;
    default:
        return 15;
        break;
    }
}

}



/// @brief Assigns a score of 5 for every exact character match and a score of 2 for every 
/// character found in the word but not in the exact position
/// @param target: The target
/// @param guess: The string entered as a guess for the target 
/// @return The score that was obtained
constexpr int get_score(std::string_view target, std::string_view guess){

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

    return scaled_converter(num_exact_matches, num_letter_in_word);//F(num_exact_matches, num_letter_in_word);
}


void show_best_initial_guesses(){
    auto [str,score] = get_best_guess<>(ALL_WORDS, ANSWERS, get_score);


    std::println("The best guess according to criterion 1 is \"{}\" with a total score of {} and average score of {:.3f}",
         str, score, static_cast<double>(score)/static_cast<double>(std::ssize(ALL_WORDS)));
}


void get_guess_score(){
    while (true){
        std::println("Enter a word to check its score or one started by the \"-\" character to exit:");
        std::string input_word;
        std::getline(std::cin, input_word);
        boost::algorithm::to_lower(input_word); 

        if (input_word.front() == '-'){
            break;
        }

        int sc_ready = get_total_score<>(ANSWERS, input_word, get_score);

        std::println("\"{}\" has a total score of {} and average score of {:.3f}",
            input_word, sc_ready, static_cast<double>(sc_ready)/static_cast<double>(std::ssize(ALL_WORDS)));

    }


}



