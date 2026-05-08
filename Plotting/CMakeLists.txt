cmake_minimum_required(VERSION 4.1)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -Wno-interference-size ")
set(CMAKE_CXX_STANDARD 23)
add_executable(Plotting)

target_sources(Plotting
    PRIVATE
        main.cpp
        plotting_engine.cpp
)

