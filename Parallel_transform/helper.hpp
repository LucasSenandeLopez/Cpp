#pragma once



//Grain size for the algorithms that do not use static allocation of tasks
constexpr unsigned long GRAIN_SIZE = 5'000;

//Maximum difference between the workload of two threads before work-stealing is performed
constexpr unsigned long TASK_STEAL_TOLERANCE = 3;

//Number of task chunks that must be completed by each thread
//before a task-stealing check is performed
constexpr unsigned long TASK_STEAL_CHECK = 3;

//Number of threads that are created by default if the hardware maximum cannot be determined
constexpr unsigned long FAILSAFE_N_THREADS = 8;

//Gets the maximum number of hardware threads allowed by the computer. If this number
//cannot be obtained, it uses the failsafe number defined in the "helper.hpp" header file 
unsigned get_n_threads();

