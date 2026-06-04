#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>



//Holds a queue of the tasks that will be executed. Once a subrange of tasks is completed,
//a thread can ask for another one
class task_queue{
private:
    std::vector<long> M_queue;

    std::atomic<unsigned long> M_idx;
    long M_cumul_offset;

public:

    task_queue(long n_tasks) : M_idx{0}{

        long const remainder = n_tasks % GRAIN_SIZE;

        long const n_elements_queue = (remainder == 0) ?  n_tasks / GRAIN_SIZE : 1 + n_tasks / GRAIN_SIZE;

        M_queue = std::vector<long>(n_elements_queue, GRAIN_SIZE);

        //An extra task in case they cannot be divided in chunks of equal sizes
        if (remainder != 0){
            M_queue[n_tasks/GRAIN_SIZE] = remainder;
        }

        M_cumul_offset = 0;

    }

    queue_rg get_range(synchronization_mechanism & sync){

        queue_rg return_rg;

        sync.lock();

        return_rg.begin_offset = M_cumul_offset;
        M_cumul_offset += M_queue[M_idx.fetch_add(1, std::memory_order_acq_rel)];
        return_rg.end_offset = M_cumul_offset;
        sync.unlock();

        return return_rg;

    }


    bool queue_not_empty(){
        return M_idx.load(std::memory_order_acquire) != M_queue.size();
    }

};






//Implements a parallel version of std::transform on a range 
//by dividing the range on subranges and then sending them to the threads via a queue
template <typename I_t, typename O_t>
void transform_queue(std::span<I_t> input, std::span<O_t> output, O_t func(const I_t &)){


    unsigned const n_threads = get_n_threads();


    task_queue queue(input.size());
    synchronization_mechanism sync;

    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);


    for (long i = 0; i < n_threads; ++i){

        vec_threads.emplace_back([&](){

            while (queue.queue_not_empty()) {

                
                queue_rg operating_range = queue.get_range(sync);

                for (long i = operating_range.begin_offset; i < operating_range.end_offset; ++i){

                    output[i] = func(input[i]);
                }
            }
        });

    }


    for (auto & th : vec_threads){
        th.join();
    }
}

