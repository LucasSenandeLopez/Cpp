//This file contains the declaration and/or definition of constants that will be used throughout the project
#pragma once
#include <array>
#include <string_view>

constexpr int N_CHARS_IN_WORD = 5; //Characters on the words that will be used to play the game
constexpr int N_ALLOWED_ATTEMPTS = 6; //Number of allowed guesses before a loss

//Total number of valid guesses; keep in mind that there number of words that can be selected as
//answers to the game (the word to be guessed) is much less than the number of valid guesses
constexpr int N_WORDS = 12972; 

//Total number of valid answers; an answer is a word that can be selected as the one to be guessed
constexpr int N_ANSWERS = 2315; 

// The arrays of guesses and answers are declared as constinit so that the arrays can be filled
// and sorted in compile time. They are not defined in this file because as this file is included,
// compiling a module that includes constants.hpp would re-perform an expensive constexpr operation
// every time the module is recompiled.
// By making it extern constinit and defining it in "constants.cpp", the operation is only done when
// "constants.cpp" itself is modified

extern constinit const std::array<std::string_view, N_WORDS> ALL_WORDS; //Valid guesses
extern constinit const std::array<std::string_view, N_ANSWERS> ANSWERS; //Valid answers


//A character whose exact position has already been determined and doesn't need to be checked again
constexpr char ALREADY_GUESSED = '*'; 

//A character that has already been used  
constexpr char ALREADY_USED = '-';


constexpr auto ENGLISH_ALPHABET = std::to_array<char>({'a','b','c','d','e','f','g','h','i','j','k',
                                                       'l','m','n','o','p','q','r','s','t','u','v',
                                                       'w','x','y','z'});