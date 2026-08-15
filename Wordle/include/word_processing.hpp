//This file contains the declaration of all the text-processing functions that are used in other parts
//of the project
#pragma once

#include <string>

void read_word(std::string & word);
char ch_to_upper(char ch);
char ch_to_lower(char ch);
bool is_upper(char ch);
void word_to_lower(std::string & word);