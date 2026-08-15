#include "wordle_game.hpp"
#include <print>

int main(){

    int games_won = 0;
    game_result_t game_result;
    Wordle wordle;
    
    do
    {
        game_result = wordle.play_new_game();
        
        if (game_result == game_result_t::game_won){
            ++games_won;
        } else {
            break;
        }
    } while (true);
    
    std::println("You had a {} game win streak", games_won);

}