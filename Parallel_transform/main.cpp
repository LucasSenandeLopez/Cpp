#include "parallel_transforms.hpp"
#include "helper.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <random>
#include <chrono>
#include <algorithm>
#include <concepts>
//#include <execution>
//#include "transform_static.hpp"

struct stack_string
{
    char data[30] {'\0'};
    short len;
};








std::vector<stack_string> get_sample(long n){


    if (n % GRAIN_SIZE != 0){
        exit(EXIT_FAILURE);
    }

    std::vector<stack_string> str_v(n);

    std::mt19937_64 gen(23);

    long idx = 0;

    for (long unsigned chunk = 0; chunk < n/GRAIN_SIZE; ++chunk){

        short length_chunk = 5 + gen() % 26;

        for (long unsigned i = 0; i < GRAIN_SIZE; ++i){
            str_v[idx].len = length_chunk;

            for (long c = 0; c < length_chunk; ++c){
                str_v[idx].data[c] += gen() % 128;
            }
            ++idx;
        }

    }

    return str_v;
}

long number_of_letters(stack_string const & str){

    long res = 0;

    for (long i = 0; i < str.len; ++i){
        res += (str.data[i] >= 'A' and str.data[i] <= 'z');
    }
    return res;
}

#include <chrono>
#include <iostream>
#include <span>
#include <print>

template <std::integral T>
void all_eq(std::vector<T> const & V1, std::vector<T> const & V2){
    for (std::size_t i = 0; i < V1.size(); ++i){
        if (V1[i] != V2.at(i)){
            
            std::println("Vectors not equal\n");
            return;
        }
    }

    std::println("Vectors are equal\n");
}
 
int main() {
    //500 000 000
    constexpr long num_samp = 1'000'000;

    std::vector<stack_string> sample_vec = get_sample(num_samp);
    std::vector<long> n_letters(num_samp);
    std::vector<long> n_letters2(num_samp);

    transform_static<stack_string, long>(sample_vec, n_letters2, number_of_letters); //0s 655ms

    long *output_begin = &n_letters[0];

    using clock = std::chrono::high_resolution_clock;

    std::print("Start\n");

    auto end = clock::now();
    auto start = clock::now();

    
    //transform_queue<stack_string, long>(sample_vec, n_letters, number_of_letters); //0s 651ms
    transform_steal<stack_string, long>(sample_vec, n_letters, number_of_letters); // 0s 649ms

    end = clock::now();

    // milliseconds
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    // seconds (double precision)
    auto sec = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();

    std::cout << "Seconds: " << sec << "\n";
    std::cout << "Milliseconds: " << ms % 1000 << "\n";

    all_eq<long>(n_letters, n_letters2);
    
}




