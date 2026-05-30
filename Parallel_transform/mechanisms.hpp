#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>

//Executes a function in a contiguous range. The function takes as arguments values 
//from the region pointed to by "input_begin" and places the result 
//in the region pointed to by "output_begin" 
template <typename I_t, typename O_t>
void execute_from(I_t * input_begin, O_t* output_begin, long const n_tasks, O_t func(I_t)){

    for (long i = 0; i < n_tasks; ++i){
        output_begin[i] = func(input_begin[i]);
    }

}


//Implements a parallel version of std::transform on a range 
//statically dividing the tasks among the threads
template <typename I_t, typename O_t>
void transform_static(I_t * input_begin, I_t * input_end, O_t* output_begin, O_t func(I_t)){


    long const n_tasks = input_end - input_begin;

    unsigned const n_threads = get_n_threads();

    long const n_tasks_by_thread = n_tasks/n_threads;
    long const remainder = n_tasks % n_threads;


    std::jthread(execute_from(input_begin, output_begin, 
                              n_tasks_by_thread + remainder,
                              func));


    for (long offset = remainder + n_tasks_by_thread; offset < n_tasks; offset += n_tasks_by_thread){

        std::jthread(execute_from(input_begin + offset, output_begin + offset, n_tasks_by_thread, func));

    }


}

struct queue_rg{
    long begin_offset;
    long end_offset;
};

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
void transform_queue(I_t * input_begin, I_t * input_end, O_t* output_begin, O_t func(I_t)){


    unsigned const n_threads = get_n_threads();


    task_queue queue(input_end - input_begin);
    synchronization_mechanism sync;

    std::vector<std::jthread> vec_threads;
    vec_threads.reserve(n_threads);


    for (long i = 0; i < n_threads; ++i){

        vec_threads.emplace_back(std::jthread([&](){

            while (queue.queue_not_empty()) {

                
                queue_rg operating_range = queue.get_range(sync);

                for (long i = operating_range.begin_offset; i < operating_range.end_offset; ++i){

                    output_begin[i] = func(input_begin[i]);
                }
            }
        }));

    }

}
