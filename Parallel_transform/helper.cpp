#include "helper.hpp"
#include <thread>

//Gets the maximum number of hardware threads allowed by the computer. If this number
//cannot be obtained, it uses the failsafe number defined in the "helper.hpp" header file 
unsigned get_n_threads(){

    if constexpr (FORCED_N_THREADS > 0){
        return static_cast<unsigned>(FORCED_N_THREADS);
    }  


    unsigned const hardware_concurrency = std::thread::hardware_concurrency();

    

    return (hardware_concurrency == 0) ? FAILSAFE_N_THREADS : hardware_concurrency;

}