#include <iostream>
#include <chrono>
#include "stdio.h"
#include "omp.h"
#include "fstream"

#define VEC_SIZE 1000000000

int main()
{
    double *vec1 = new double[VEC_SIZE];
    double res = 0;

    for (int i = 0; i < VEC_SIZE; i++)
    {
        vec1[i] = 1;
    }

    auto start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel
    {
        int num_threads = omp_get_num_threads();
        std::cout << num_threads << std::endl;
        int size_per_thread = VEC_SIZE / num_threads;
        int thread_id = omp_get_thread_num();
        int start = thread_id * size_per_thread;
        int end = thread_id == num_threads - 1 ? VEC_SIZE : (thread_id + 1) * size_per_thread;

        #pragma omp critical
        for (int i = start; i < end; i++)
        {
            res += vec1[i];
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Parallel time: " << duration.count() << " ms\n";
    // std::ofstream file("res.txt", std::ios::out);

    // for (int i = 0; i < VEC_SIZE; i++)
    // {
    //     file << res[i] << std::endl;
    // }

    std::cout << res << std::endl;

    return 0;
}
