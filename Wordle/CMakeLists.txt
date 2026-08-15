cmake_minimum_required(VERSION 4.1)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -Wno-interference-size ")
set(CMAKE_CXX_STANDARD 23)
add_executable(Wordle)

target_sources(Wordle
    PRIVATE
        src/constants.cpp
        src/word_processing.cpp
        src/wordle_game.cpp
        src/main.cpp
)

target_include_directories(Wordle PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(Wordle PRIVATE -fconstexpr-ops-limit=2000000000)