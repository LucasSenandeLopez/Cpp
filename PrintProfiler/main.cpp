#include <print>
#include <format>
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <cstdio>
#include "chronometer.hpp"

constexpr unsigned long N_LINES_TO_PRINT = 100'000UL;
constexpr unsigned long N_TRIALS = 300UL;
constexpr auto OUTPUT_FILEPATH = "~/out_benchmark.txt";



void print_std_ofstream_endl(std::ofstream & output){

    for (auto i = 0UL; i < N_LINES_TO_PRINT; ++i){
        output << "This is the line " << i << '/' << N_LINES_TO_PRINT << " like this" << std::endl;
    }
    
}
void print_std_ofstream_newline(std::ofstream & output){

    for (auto i = 0UL; i < N_LINES_TO_PRINT; ++i){
        //Newline is in a separate string (character) for a fair comparison with the endl version
        output << "This is the line " << i << '/' << N_LINES_TO_PRINT << " like this" << '\n';
    }
}

void print_std_ofstream_format(std::ofstream & output){

    for (auto i = 0UL; i < N_LINES_TO_PRINT; ++i){
        //Newline is in a separate string (character) for a fair comparison with the endl version
        output << std::format("This is the line {}/{} like this {}", i, N_LINES_TO_PRINT, '\n'); 
    }
}


void print_std_format_print(std::ofstream & output){

    for (auto i = 0UL; i < N_LINES_TO_PRINT; ++i){
        //Newline is in a separate string (character) for a fair comparison with the endl version
        std::print(output, "{}", std::format("This is the line {}/{} like this {}", i, N_LINES_TO_PRINT, '\n')); 
    }
}

void print_std_print(std::ofstream & output){

    for (auto i = 0UL; i < N_LINES_TO_PRINT; ++i){
        //Newline is in a separate string (character) for a fair comparison with the endl version
        std::print(output, "This is the line {}/{} like this {}", i, N_LINES_TO_PRINT, '\n'); 
    }
}


template <auto Benchmarked_function>
requires (std::invocable<decltype(Benchmarked_function), std::ofstream&>)
void benchmark(std::string_view const str, std::ofstream & output){
    Chronometer chronometer;
    std::print("============================{}============================", str);

    chronometer.start_chronometer();

    for (auto i = 0UL; i < N_TRIALS; ++i){
        std::invoke(Benchmarked_function, output);
    }
    
    chronometer.finish_and_print();
}

void benchmark_fprintf(std::string_view str){

    FILE* fp = std::fopen("out_benchmark.txt", "w");

    if (!fp){
        std::cerr << "helo\n";
    }
     
    std::print("============================{}============================", str);
    Chronometer chronometer;

    chronometer.start_chronometer();
    for (auto i = 0UL; i < N_TRIALS; ++i){
        for (auto j = 0UL; j < N_LINES_TO_PRINT; ++j){
            //Newline is in a separate string (character) for a fair comparison with the endl version
            std::fprintf(fp, "This is the line %lu/%lu like this %c", j, N_LINES_TO_PRINT, '\n'); 
        }
    }
    chronometer.finish_and_print();
    std::fclose(fp);
}




int main(){

    std::ofstream output(OUTPUT_FILEPATH);
    
    benchmark<print_std_ofstream_endl>(" Benchmark std::ofstream with std::endl ", output);
    benchmark<print_std_ofstream_newline>(" Benchmark std::ofstream with newline ", output);
    benchmark<print_std_ofstream_format>(" Benchmark std::ofstream with std::format ", output);
    benchmark<print_std_format_print>(" Benchmark std::print with std::format ", output);
    benchmark<print_std_print>(" Benchmark std::print ", output);
    benchmark_fprintf( "Benchmark fprintf ");

    return 0;
}


