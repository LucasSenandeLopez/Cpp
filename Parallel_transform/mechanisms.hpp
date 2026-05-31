#pragma once

#include "general.hpp"
#include "helper.hpp"
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>



namespace{

    constexpr unsigned long N_STEAL = BATCH_STEAL_TOLERANCE/2 + 1;
    constexpr long AVAILABLE = -1; //Indicates that a thread ID is available for stealing of sending work

    constexpr bool WAIT_UNTIL_SIGNALLED = false;
}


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

    long const n_tasks_per_thread = n_tasks/n_threads;
    long const remainder = n_tasks % n_threads;


    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);

    vec_threads.emplace_back(std::thread(execute_from(input_begin, output_begin, 
                              n_tasks_per_thread + remainder,
                              func)));


    for (long offset = remainder + n_tasks_per_thread; offset < n_tasks; offset += n_tasks_per_thread){

        vec_threads.emplace_back(
            std::thread(execute_from(input_begin + offset, output_begin + offset, 
                                        n_tasks_per_thread, func)));

    }

    for (auto & th : vec_threads){
        th.join();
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

    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);


    for (long i = 0; i < n_threads; ++i){

        vec_threads.emplace_back(std::thread([&](){

            while (queue.queue_not_empty()) {

                
                queue_rg operating_range = queue.get_range(sync);

                for (long i = operating_range.begin_offset; i < operating_range.end_offset; ++i){

                    output_begin[i] = func(input_begin[i]);
                }
            }
        }));

    }


    for (auto & th : vec_threads){
        th.join();
    }
}

//Controls the tasks for a single thread
struct local_thread_manager{

    std::vector<queue_rg> M_tasks;
    unsigned long M_current_idx;

    local_thread_manager (long const begin_idx,  long const end_idx) : M_current_idx{0} {

        long const region_size = end_idx - begin_idx;

        M_tasks.resize(region_size/GRAIN_SIZE + region_size % GRAIN_SIZE);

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
    void steal_tasks(std::array<queue_rg, N_STEAL> const & buffer){

        M_current_idx -= N_STEAL;
        for (unsigned long i = 0; i < N_STEAL; ++i){

            M_tasks[M_current_idx + i] = buffer[i];
        }

    }


    //Sends N_STEAL tasks to a buffer so they are taken on by another thread
    void transfer_tasks(std::array<queue_rg, N_STEAL>  & buffer){

        
        for (unsigned long i = 0; i < N_STEAL; ++i){

            buffer[i] = M_tasks[M_current_idx + i];
        }

        M_current_idx += N_STEAL;
    }
};


//TODO: escribir el constructor
struct global_thread_manager{

    std::vector<long> M_batches_remaning_by_thread;
    
    alignas(std::hardware_destructive_interference_size) std::atomic<unsigned int> M_counter{0};

    alignas(std::hardware_destructive_interference_size) std::atomic<long> M_next_transfer_receiver{AVAILABLE};
    alignas(std::hardware_destructive_interference_size) std::atomic<long> M_next_transfer_sender{AVAILABLE};

    alignas(std::hardware_destructive_interference_size) std::atomic_flag M_can_proceed{false};
    alignas(std::hardware_destructive_interference_size) std::atomic_flag M_can_send_next{false};

    alignas(std::hardware_destructive_interference_size) std::array<queue_rg, N_STEAL> M_task_transfer_buffer; 
    
    global_thread_manager(long const n_tasks, long const n_threads){

        long const n_batches_per_thread = n_tasks / (n_threads * GRAIN_SIZE);
        long const remainder = n_tasks % (n_threads * GRAIN_SIZE);


        M_batches_remaning_by_thread = std::vector<long>(n_threads, n_batches_per_thread);
        M_batches_remaning_by_thread[0] += remainder;

    }

    //This functions allows the current thread to check if it is eligible to transfer or steal 
    //tasks from anotherone of the threads. In that case, the transfer is performed. 
    //The function returns the extra workload that the thread will have after running it
    long check_transfer(long const thread_id, local_thread_manager & local_manager){

        if (thread_id == M_next_transfer_receiver.load(std::memory_order_acquire)){

            //The thread will wait until its request for more work is fulfilled
            M_can_proceed.wait(WAIT_UNTIL_SIGNALLED, std::memory_order_acquire);

            local_manager.steal_tasks(M_task_transfer_buffer);

            //Indicates that another steal can be performed
            M_next_transfer_receiver.store(AVAILABLE, std::memory_order_release);
            
            //This makes sure that the next batch of data is stolen only when
            //it has been sent into the buffer
            M_can_proceed.clear(std::memory_order_release);

            M_batches_remaning_by_thread[thread_id] += N_STEAL;
            
            //Notifies another thread that it can steal
            
            M_can_send_next.test_and_set(std::memory_order_acq_rel);
            M_can_send_next.notify_one();

            return N_STEAL;

        } else if (thread_id == M_next_transfer_sender.load(std::memory_order_acquire)) {

            local_manager.transfer_tasks(M_task_transfer_buffer);
            M_batches_remaning_by_thread[thread_id] -= N_STEAL;

            //Tells the waiting thread it can resume
            M_can_proceed.test_and_set(std::memory_order_release);
            M_can_proceed.notify_one();

            //Indicates that another transfer can be performed
            M_next_transfer_sender.store(AVAILABLE, std::memory_order_release);

            
            return -N_STEAL;
        } 
        return 0;
    }

    //This function makes the current thread check if any other is eligible for work stealing
    //and in that case, the setup for the trasnfer is made.
    //The min_preference_id argument allows a thread to be the first to be considered for
    // receiving more work. 
    void check_task_steal_availability(synchronization_mechanism & sync, long min_preference_id){

        
        //If a transfer is currently under way, we wait until it is completed
        M_can_send_next.wait(WAIT_UNTIL_SIGNALLED, std::memory_order_acquire);

        //Because only one notification is sent at a time, only one requesting thread
        //will
        M_can_send_next.clear(std::memory_order_release);
        
        sync.lock();
        long min_id = M_batches_remaning_by_thread[min_preference_id];
        long max_id = M_batches_remaning_by_thread[0];
        
        
        for (long thread_id = 0; thread_id < M_batches_remaning_by_thread.size(); ++thread_id)
        {
            if (M_batches_remaning_by_thread[thread_id] < M_batches_remaning_by_thread[min_id]){
                std::swap(min_id, thread_id);
            } else if (M_batches_remaning_by_thread[thread_id] > M_batches_remaning_by_thread[max_id]){
                std::swap(max_id, thread_id);
            }

            //If two threads have sufficiently imbalanced workloads, the setup for 
            // work stealing is performed
            if (max_id - min_id > BATCH_STEAL_TOLERANCE){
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
    I_t * input_begin;
    O_t * output_begin;
};


template <typename I_t, typename O_t>
void worksteal_thread_function(worksteal_thread_info<I_t, O_t> const thread_info,
                                synchronization_mechanism & sync,
                                global_thread_manager & global_manager){

    local_thread_manager local_manager(idx_begin, idx_end);

    long num_batches_remaining = local_manager.M_tasks.size();

    while (num_batches_remaining > 0) {


        queue_rg operating_range = local_manager.consume();

        for (long i = operating_range.begin_offset; i < operating_range.end_offset; ++i){

            output_begin[i] = func(input_begin[i]);
        }

        global_manager.notify_task_done(thread_id, sync);
        --num_batches_remaining;


        //If there are no tasks, a steal check is performed
        if (num_batches_remaining == 0){

            global_manager.check_task_steal_availability(sync, thread_id);

        }

        //If no more work is received, the thread can finish execution. Otherwise,
        // further execution can proceed
        num_batches_remaining += global_manager.check_transfer(thread_id, local_manager);
        
        
    }
};




//Implements a parallel version of std::transform on a range 
//by dividing the range on subranges. The tasks are initiall evenly divided but 
//work stealing is performed if one thread finishes much earlier than another.
//This tolerance is set by the BATCH_STEAL_TOLERANCE value in "helper.hpp"
template <typename I_t, typename O_t>
void transform_steal(I_t * input_begin, I_t * input_end, O_t* output_begin, O_t func(I_t)){


    unsigned const n_threads = get_n_threads();
    long const n_tasks = input_end - input_begin;

    global_thread_manager global_manager(n_tasks, n_threads);
    
    long const n_tasks_per_thread = n_tasks/n_threads;
    long const remainder = n_tasks % n_threads;

    synchronization_mechanism sync;

    std::vector<std::thread> vec_threads;
    vec_threads.reserve(n_threads);




    worksteal_thread_info<I_t, O_t> info;
    info.input_begin = input_begin;
    info.output_begin = output_begin;
    info.idx_begin = 0;
    info.idx_end = n_tasks_per_thread + remainder;
    info.thread_id = 0;

    vec_threads.emplace_back(std::thread(worksteal_thread_function(info, std::ref(sync), std::ref(global_manager))));
    

    for (long tid = 1; tid < n_threads; ++tid){

        info.thread_id = tid;
        info.idx_begin = info.idx_end;
        info.idx_end += n_tasks_per_thread;

        vec_threads.emplace_back(std::thread(worksteal_thread_function(info, std::ref(sync), std::ref(global_manager))));

    }

    for (std::thread & th : vec_threads){
        th.join();
    }

}
