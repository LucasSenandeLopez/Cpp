#include "constants.hpp"
#include "word_processing.hpp"
#include <string>
#include <iostream>
#include <print>


/// @brief Determines whether a character is an uppercase character in the english alphabet
/// @param ch 
/// @return "true" is the character is an uppercase english alphabet letter. "false" otherwise
bool is_upper(char ch){
    return (ch >= 'A' and ch <= 'Z');
}


/// @brief Makes all the letters the the word lowercase 
/// @param word: The word to turn into lowercase. Assumes all the characters are in the english alphabet
void word_to_lower(std::string & word){

    for (char & ch : word){
        //for ASCII characters, the code for lowercase letters are their uppercase analog plus 32            
        if (is_upper(ch)){
            ch += 32;
        }
    }
}

namespace{
    /// @brief Determines whether a character is a lowercase character in the english alphabet
    /// @param ch 
    /// @return "true" is the character is a lowercase english alphabet letter. "false" otherwise
    bool is_lower(char ch){
        return (ch >= 'a' and ch <= 'z');
    }


    /// @brief Determines whether the word is of valid length
    /// @param word: The word for which the validity of its length will be assessed
    /// @return false or true
    inline bool word_has_valid_length(std::string const & word){
        return word.size() == N_CHARS_IN_WORD;
    }


    /// @brief Determines whether the character is a part of the characters in the english alphabet
    /// @param ch : The character
    /// @return true if it is part of the english lphabet and false otherwise
    inline bool is_ch_alphabetical(char ch){
        return is_upper(ch) or is_lower(ch);
    }

    /// @brief Determines whether the word is formed by characters in the english alphabet
    /// @param word : The word
    /// @return "true" if all characters are letters in the english aplhabet. "false" otherwise.
    bool is_word_alphabetical(std::string const & word){
        
        for (char ch : word){
            if (not is_ch_alphabetical(ch)){
                return false;
            }
        }
        return true;
    }

    /// @brief Checks whether a sequence of lowercase english alphabet characters is a word on the list 
    /// @param word: The sequence of characters 
    /// @return "true" if the word is on the list of valid word guesses. "false" otherwise
    bool is_word_in_list(std::string const & word){
    
        int prev_mid = 0;

        int begin = 0;
        int end = N_WORDS - 1;
        int mid = (N_WORDS - 1)/2;

        while (prev_mid != mid){

            if (word < ALL_WORDS[mid]){
                end = mid;
            } else if (word > ALL_WORDS[mid]){
                begin = mid;
            } else {
                break;
            }
            prev_mid = mid;
            mid = (end + begin)/2;
        }
        
        return word == ALL_WORDS[mid];
    }
}



/// @brief Reads a word from the command line. If the word is not valid or not in the word list,
/// a different one is asked
/// @param word 
void read_word(std::string & word){
    new_word:
    
    std::println("Enter a {} character word:\n", N_CHARS_IN_WORD);
    std::getline(std::cin, word);

    if (not word_has_valid_length(word)){
        std::println("Word does not have valid length.");
        goto new_word;
    }

    if (not is_word_alphabetical(word)){
        std::println("The word can only contain characters in the english alphabet.");
        goto new_word;
    }

    word_to_lower(word);

    if (not is_word_in_list(word)){
        std::println("The word you entered is not in the list of words.");
        goto new_word;
    }

  
}

/// @brief If ch is a lowercase character, it turns it into uppercase. Otherwise it does nothing
/// @param ch 
/// @return The character
char ch_to_upper(char ch){
    return is_lower(ch) ? ch - 32 : ch;
}
/// @brief If ch is an uppercase character, it turns it into lowercase. Otherwise it does nothing
/// @param ch 
/// @return The character
char ch_to_lower(char ch){
    return is_upper(ch) ? ch + 32 : ch;
}

