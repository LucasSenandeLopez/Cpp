cmake_minimum_required(VERSION 4.1)
set("${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG -Wno-interference-size")
set(CMAKE_CXX_STANDARD 23)
add_executable(Parallel_transform)

target_sources(Parallel_transform
    PRIVATE
        main.cpp
        helper.cpp
)

