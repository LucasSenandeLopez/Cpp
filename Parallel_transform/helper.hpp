#pragma once



//Grain size for the algorithms that do not use static allocation of tasks
constexpr unsigned long GRAIN_SIZE = 5'000;

//Maximum difference between the workload of two threads before work-stealing is performed
constexpr unsigned long BATCH_STEAL_TOLERANCE = 3;


//Number of threads that are created by default if the hardware maximum cannot be determined
constexpr unsigned long FAILSAFE_N_THREADS = 8;

constexpr long FORCED_N_THREADS = -1; //-1 if no number is forced

//Gets the maximum number of hardware threads allowed by the computer. If this number
//cannot be obtained, it uses the failsafe number defined in the "helper.hpp" header file 
unsigned get_n_threads();

struct queue_rg{
    long begin_offset;
    long end_offset;
};




