#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>
#include <span>
#include <mutex>
#include <semaphore>
#include <print>
#include <iostream>
namespace{

    //constexpr unsigned long N_STEAL = BATCH_STEAL_TOLERANCE/2 + 1;
    constexpr long AVAILABLE = -1; //Indicates that a thread ID is available for stealing of sending work
    constexpr long UNAVAILABLE = -2; //Indicates that a thread ID is available for stealing of sending work

    constexpr bool WAIT_UNTIL_SIGNALLED = false;

    constexpr std::size_t FALSE_SHARING_OFFSET = std::hardware_destructive_interference_size;
}


//Controls the tasks for a single thread
struct local_thread_manager{

    std::vector<queue_rg> M_tasks;
    unsigned long M_current_idx;
    unsigned long M_num_batches_remaining;

    local_thread_manager (long const begin_idx,  long const end_idx) : M_current_idx{0} {

        long const region_size = end_idx - begin_idx;
        long extra = (region_size % GRAIN_SIZE != 0);

        M_tasks.resize(region_size/GRAIN_SIZE + extra);

        long first_offset = begin_idx;

        //The tasks at first correspond to a contiguous region of indices
        for (queue_rg & rg : M_tasks){
            rg.begin_offset = first_offset;
            rg.end_offset = first_offset + GRAIN_SIZE;

            first_offset += GRAIN_SIZE;
        }

        //If the sindex region ize is not a multiple of the grain size, then
        //the region has a smaller length
        if (region_size % GRAIN_SIZE != 0){
            M_tasks[M_tasks.size() - 1].end_offset = M_tasks[M_tasks.size() - 1].begin_offset + region_size % GRAIN_SIZE;
        }

    }


    queue_rg consume(){

        return M_tasks[M_current_idx++];
    }

    //Steals N_STEAL tasks from another thread
    void steal_tasks(std::vector<queue_rg> const & buffer){

        M_current_idx -= buffer.size();
        for (unsigned long i = 0; i < buffer.size(); ++i){

            M_tasks[M_current_idx + i] = buffer[i];
        }

    }


    //Sends N_STEAL tasks to a buffer so they are taken on by another thread
    void transfer_tasks(std::vector<queue_rg>  & buffer){

        buffer.resize(M_num_batches_remaining/2 + 1);
        
        for (unsigned long i = 0; i < buffer.size(); ++i){

            buffer[i] = M_tasks[M_current_idx + i];
        }

        M_current_idx += buffer.size();
    }
};



struct global_thread_manager{

    std::vector<long> M_batches_remaning_by_thread;
    
    alignas(FALSE_SHARING_OFFSET) std::atomic<unsigned int> M_counter{0};

    alignas(FALSE_SHARING_OFFSET) std::atomic<long> M_next_transfer_receiver{AVAILABLE};
    alignas(FALSE_SHARING_OFFSET) std::atomic<long> M_next_transfer_sender{AVAILABLE};

    alignas(FALSE_SHARING_OFFSET) std::atomic_flag M_can_proceed{false};

    alignas(FALSE_SHARING_OFFSET) std::vector<queue_rg> M_task_transfer_buffer; 

    alignas(FALSE_SHARING_OFFSET) std::mutex M_mutex; 


    global_thread_manager(long const n_tasks, long const n_threads){

        long const n_batches_per_thread = n_tasks / (n_threads * GRAIN_SIZE);
        long const remainder = n_tasks % (n_threads * GRAIN_SIZE);


        M_batches_remaning_by_thread = std::vector<long>(n_threads, n_batches_per_thread);
        M_batches_remaning_by_thread[0] += remainder;

        M_task_transfer_buffer.reserve(n_batches_per_thread/2 + 1);

    }

    //This functions allows the current thread to check if it is eligible to transfer or steal 
    //tasks from anotherone of the threads. In that case, the transfer is performed. 
    //The function returns the extra workload that the thread will have after running it
    long check_transfer(long const thread_id, local_thread_manager & local_manager){

        if (thread_id == M_next_transfer_receiver.load(std::memory_order_acquire)){

            //The thread will wait until its request for more work is fulfilled
            //by the sender
            M_can_proceed.wait(WAIT_UNTIL_SIGNALLED, std::memory_order_acquire);

            local_manager.steal_tasks(M_task_transfer_buffer);

            //Indicates that another steal can be performed
            M_next_transfer_receiver.store(AVAILABLE, std::memory_order_release);
            
            M_batches_remaning_by_thread[thread_id] += M_task_transfer_buffer.size();
            
            //This makes sure that the next batch of data is stolen only when
            //it has been sent into the buffer
            M_can_proceed.clear(std::memory_order_release);
            //M_semaphore.release();

            return M_task_transfer_buffer.size();

        } else if (thread_id == M_next_transfer_sender.load(std::memory_order_acquire)) {

            local_manager.transfer_tasks(M_task_transfer_buffer);

            M_batches_remaning_by_thread[thread_id] -= M_task_transfer_buffer.size();

            //Tells the waiting thread it can resume
            M_can_proceed.test_and_set(std::memory_order_release);
            M_can_proceed.notify_one();

            //Indicates that another transfer can be performed
            M_next_transfer_sender.store(AVAILABLE, std::memory_order_release);

            
            return -M_task_transfer_buffer.size();
        } 
        return 0;
    }

    //This function makes the current thread check if any other is eligible for work stealing
    //and in that case, the setup for the trasnfer is made.
    //The min_preference_id argument allows a thread to be the first to be considered for
    // receiving more work. 
    void check_task_steal_availability(synchronization_mechanism & sync, long min_preference_id){

        long min_id = min_preference_id;
        long max_id = 0;
    

        if (M_next_transfer_sender.load(std::memory_order_acquire) == AVAILABLE and
            M_next_transfer_receiver.load(std::memory_order_acquire) == AVAILABLE){

            return;
                
        }
           
        sync.lock();
        

        for (long thread_id = 0; thread_id < M_batches_remaning_by_thread.size(); ++thread_id)
        {
            if (M_batches_remaning_by_thread[thread_id] < M_batches_remaning_by_thread[min_id]){
                std::swap(min_id, thread_id);
            } else if (M_batches_remaning_by_thread[thread_id] > M_batches_remaning_by_thread[max_id]){
                std::swap(max_id, thread_id);
            }

            //If two threads have sufficiently imbalanced workloads, the setup for 
            // work stealing is performed
            if (M_batches_remaning_by_thread[max_id] - M_batches_remaning_by_thread[min_id] > BATCH_STEAL_TOLERANCE){
                M_next_transfer_sender.store(max_id, std::memory_order_release);
                M_next_transfer_receiver.store(min_id, std::memory_order_release);
                break;
            }

        }

        sync.unlock();
        
    }


    //Notifies that the thread has completed a task chunk, this must use a synchronization
    //mechanism so it doesn't interfere with the check_task_steal_availability function 
    void notify_task_done(long const thread_id, synchronization_mechanism & sync){
        sync.lock();
        M_batches_remaning_by_thread[thread_id] -= 1;
        sync.unlock();
    }
};


template <typename I_t, typename O_t>
struct worksteal_thread_info
{
    long thread_id;
    long idx_begin;
    long idx_end;
    long total_end;
    I_t * input_begin;
    O_t * output_begin;
};


template <typename I_t, typename O_t>
void worksteal_thread_function(worksteal_thread_info<I_t, O_t> const thread_info,
                                synchronization_mechanism * sync_ptr,
                                global_thread_manager * global_manager_ptr,
                                O_t func(const I_t &)){


    local_thread_manager local_manager(thread_info.idx_begin, thread_info.idx_end);

    

    global_thread_manager & global_manager = *global_manager_ptr; 
    synchronization_mechanism & sync = *sync_ptr; 

    local_manager.M_num_batches_remaining = local_manager.M_tasks.size();
        
    while (local_manager.M_num_batches_remaining > 0) {

        queue_rg operating_range = local_manager.consume();

        for (long i = operating_range.begin_offset; i < operating_range.end_offset; ++i){

            thread_info.output_begin[i] = func(thread_info.input_begin[i]);
        }
        
        global_manager.notify_task_done(thread_info.thread_id, sync);
        
        --local_manager.M_num_batches_remaining;


        //If there are no tasks, a steal check is performed
        if (local_manager.M_num_batches_remaining == 0){

            global_manager.check_task_steal_availability(sync, thread_info.thread_id);

        }

        
        //If no more work is received, the thread can finish execution. Otherwise,
        // further execution can proceed
        local_manager.M_num_batches_remaining += global_manager.check_transfer(thread_info.thread_id, local_manager);
        
        
    }
};




//Implements a parallel version of std::transform on a range 
//by dividing the range on subranges. The tasks are initiall evenly divided but 
//work stealing is performed if one thread finishes much earlier than another.
//This tolerance is set by the BATCH_STEAL_TOLERANCE value in "helper.hpp"
template <typename I_t, typename O_t>
void transform_steal(std::span<I_t> input, std::span<O_t> output, O_t func(const I_t &)){


    unsigned const n_threads = get_n_threads();
    long const n_tasks = input.size();

    global_thread_manager global_manager(n_tasks, n_threads);
    
    long const n_tasks_per_thread = n_tasks/n_threads;
    long const remainder = n_tasks % n_threads;

    synchronization_mechanism sync;

    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);



    worksteal_thread_info<I_t, O_t> info;
    info.input_begin = input.data();
    info.output_begin = output.data();
    info.idx_begin = 0;
    info.idx_end = n_tasks_per_thread + remainder;
    info.thread_id = 0;
    info.total_end = n_tasks;

    vec_threads.emplace_back(worksteal_thread_function<I_t, O_t>, info, &sync, &global_manager, func);
    

    for (long tid = 1; tid < n_threads; ++tid){

        info.thread_id = tid;
        info.idx_begin = info.idx_end;
        info.idx_end += n_tasks_per_thread;

        vec_threads.emplace_back(worksteal_thread_function<I_t, O_t>, info, &sync, &global_manager, func);

    }

    for (std::thread & th : vec_threads){
        th.join();
    }

}