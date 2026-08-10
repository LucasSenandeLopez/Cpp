cmake_minimum_required(VERSION 4.1)
project(Cpp)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -Wno-interference-size")
add_subdirectory(Plotting)
add_subdirectory(Parallel_transform)
add_subdirectory(PrintProfiler)
