cmake_minimum_required(VERSION 4.1)
project(Cpp)


add_subdirectory(Plotting)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -Wno-interference-size ")