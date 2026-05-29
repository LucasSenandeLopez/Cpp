#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>

//Executes a function in a contiguous range. The function takes as arguments values 
//from the region pointed to by "input_begin" and places the result 
//in the region pointed to by "output_begin" 
template <typename T>
void execute_from(T * input_begin, T* output_begin, long const n_tasks, T func(T)){

    for (long i = 0; i < n_tasks; ++i){
        output_begin[i] = func(input_begin[i]);
    }

}


//Implements a parallel version of std::transform on a range 
//statically dividing the tasks among the threads
template <typename T>
void transform_static(T * input_begin, T * input_end, T* output_begin, T func(T)){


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



class task_queue{
private:
    std::vector<long> M_queue;
    std::atomic<unsigned long> M_idx;

public:

    task_queue(long n_tasks) : M_idx{0}{

        long const remainder = n_tasks % GRAIN_SIZE;

        long const n_elements_queue = (remainder == 0) ? n_tasks / GRAIN_SIZE : 1 + n_tasks / GRAIN_SIZE;

        M_queue = std::vector<long>(n_elements_queue, GRAIN_SIZE);

        //An extra task in case they cannot be evenly divided in chunk
        if (remainder != 0){
            M_queue[n_tasks/GRAIN_SIZE] = remainder;
        }
    }

    long get_element(synchronization_mechanism & sync){

        sync.lock();
        long element = M_queue[M_idx.fetch_add(1, std::memory_order_acq_rel)];
        sync.unlock();

        return element;

    }


    bool queue_empty(){
        return M_idx.load(std::memory_order_acquire) != M_queue.size();
    }

};






//Implements a parallel version of std::transform on a range 
//by dividing the range on subranges and then sending them to the threads via a queue
template <typename T>
void transform_queue(T * input_begin, T * input_end, T* output_begin, T func(T)){


    unsigned const n_threads = get_n_threads();


    task_queue queue(input_end - input_begin);
    synchronization_mechanism sync;

    std::vector<std::jthread> vec_threads;
    vec_threads.reserve(n_threads);



    std::jthread(execute_from(input_begin, output_begin, 
                              n_tasks_by_thread + remainder,
                              func));


    for (long offset = remainder + n_tasks_by_thread; offset < n_tasks; offset += n_tasks_by_thread){

        std::jthread(execute_from(input_begin + offset, output_begin + offset, 
                     n_tasks_by_thread,
                     func));

    }


}
