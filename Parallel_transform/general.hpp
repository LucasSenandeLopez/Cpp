#pragma once

#include <mutex>

//Synchronization mechanism used in the project. It is defined as a custom class
//so as to simplify changing the mechanism
class synchronization_mechanism {
private:
    std::mutex M_mutex;

public: 

    void lock(){
        M_mutex.lock();
    }

    void unlock(){
        M_mutex.unlock();
    }


};
