#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>
#include <span>



//Executes a function in a contiguous range. The function takes as arguments values 
//from the region pointed to by "input_begin" and places the result 
//in the region pointed to by "output_begin" 
template <typename I_t, typename O_t>
void execute_from(std::span<I_t> input, std::span<O_t> output, 
    long const i_begin,
    long const i_end, O_t func(const I_t &)){

    for (long i = i_begin; i < i_end; ++i){
        output[i] = func(input[i]);
    }

}



//Implements a parallel version of std::transform on a range 
//statically dividing the tasks among the threads
template <typename I_t, typename O_t>
void transform_static(std::span<I_t> input, std::span<O_t> output, O_t func(const I_t &)){


    long const n_tasks = input.size();

    unsigned const n_threads = get_n_threads();

    long const n_tasks_per_thread = n_tasks/n_threads;
    long const remainder = n_tasks % n_threads;


    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);



    vec_threads.emplace_back(execute_from<I_t, O_t>, input, output, 0,
                              n_tasks_per_thread + remainder,
                              func);


    for (long offset = remainder + n_tasks_per_thread; offset < n_tasks; offset += n_tasks_per_thread){

        vec_threads.emplace_back(
            execute_from<I_t, O_t>, input , output, offset, 
                                        offset + n_tasks_per_thread, func);

    }

    for (auto & th : vec_threads){
        th.join();
    }

}


