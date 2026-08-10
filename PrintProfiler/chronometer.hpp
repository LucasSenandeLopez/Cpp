#pragma once
#include <chrono>
#include <print>


class Chronometer{
private:

    std::chrono::_V2::steady_clock::time_point M_start;
    std::chrono::_V2::steady_clock::time_point M_end;


    void M_print_spanned_time(){

        std::chrono::nanoseconds duration = M_end - M_start;
        auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(duration).count();

        long milliseconds = microseconds / 1000;
        long remaining_microseconds = microseconds % 1000;

        std::println("\nRuntime: {} milliseconds and {} microseconds\n", milliseconds, remaining_microseconds);
    }

public:
    inline void start_chronometer(){
        M_start = std::chrono::steady_clock::now();
    }

    inline void finish_chronometer(){
        M_end = std::chrono::steady_clock::now();
    }

    void finish_and_print(){
        this->finish_chronometer();
        this->M_print_spanned_time();
    }
};