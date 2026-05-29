#pragma once



//Grain size for the algorithms that do not use static allocation of tasks
constexpr unsigned long GRAIN_SIZE = 150;

//Number of threads that are created by default if the hardware maximum cannot be determined
constexpr unsigned long FAILSAFE_N_THREADS = 8;

unsigned get_n_threads();

