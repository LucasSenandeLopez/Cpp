#include "best_guesses.hpp"
#include <print>
#include <string>
#include <iostream>
#include <boost/algorithm/string.hpp>


int main(){

    auto [str,score] = get_best_guess<>(ALL_WORDS, ANSWERS, get_score_basic);


    std::println("The best guess is \"{}\" with a total score of {} and average score of {:.3f}",
         str, score, static_cast<double>(score)/static_cast<double>(std::ssize(ALL_WORDS)));

    //TODO: Create validity check
    while (true){
        std::println("Enter a word to check its score or one started by the \"-\" character to exit:");
        std::string input_word;
        std::getline(std::cin, input_word);
        boost::algorithm::to_lower(input_word); 

        if (input_word.front() == '-'){
            break;
        }

        int sc_ready = get_total_score<>(ANSWERS, input_word, get_score_basic);

        std::println("\"{}\" has a total score of {} and average score of {:.3f}",
            input_word, sc_ready, static_cast<double>(sc_ready)/static_cast<double>(std::ssize(ALL_WORDS)));

    }



}