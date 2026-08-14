cmake_minimum_required(VERSION 4.1)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -Wno-interference-size ")
set(CMAKE_CXX_STANDARD 23)
add_executable(Wordle)

target_sources(Wordle
    PRIVATE
        constants.cpp
        word_processing.cpp
        wordle_game.cpp
        main.cpp
)

target_compile_options(Wordle PRIVATE -fconstexpr-ops-limit=2000000000)