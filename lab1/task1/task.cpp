#include <iostream>
#include <chrono>
#include <omp.h>
#include <fstream>
#include <vector>

#define VEC_SIZE 10000

int main()
{
    double *vec = new double[VEC_SIZE];
    double **mat = new double*[VEC_SIZE];
    double *res = new double[VEC_SIZE];
    
    for (int i = 0; i < VEC_SIZE; i++) {
        mat[i] = new double[VEC_SIZE];
    }

    auto start_total = std::chrono::high_resolution_clock::now();

    #pragma omp parallel
    {
        int num_threads = omp_get_num_threads();
        int thread_id = omp_get_thread_num();
        int rows_per_thread = VEC_SIZE / num_threads;
        int start_row = thread_id * rows_per_thread;
        int end_row = (thread_id == num_threads - 1) ? VEC_SIZE : (thread_id + 1) * rows_per_thread;
        
        for (int i = start_row; i < end_row; i++) {
            vec[i] = i + 1;
            
            for (int k = 0; k < VEC_SIZE; k++) {
                mat[i][k] = i + k;
            }
        }
    }
    
    auto init_end = std::chrono::high_resolution_clock::now();
    
    auto start_mult = std::chrono::high_resolution_clock::now();
    
    #pragma omp parallel
    {
        int num_threads = omp_get_num_threads();
        int thread_id = omp_get_thread_num();
        int rows_per_thread = VEC_SIZE / num_threads;
        int start = thread_id * rows_per_thread;
        int end = (thread_id == num_threads - 1) ? VEC_SIZE : (thread_id + 1) * rows_per_thread;
        
        for (int i = start; i < end; i++) {
            res[i] = 0;
            for (int k = 0; k < VEC_SIZE; k++) {
                res[i] += mat[i][k] * vec[k];
            }
        }
    }
    
    auto end_total = std::chrono::high_resolution_clock::now();
    
    auto init_duration = std::chrono::duration_cast<std::chrono::milliseconds>(init_end - start_total);
    auto mult_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_total - start_mult);
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_total - start_total);
    
    std::cout << "Init time (parallel): " << init_duration.count() << " ms\n";
    std::cout << "Multiplication time (parallel): " << mult_duration.count() << " ms\n";
    std::cout << "Total time: " << total_duration.count() << " ms\n";
    
    std::ofstream file("res.txt");
    for (int i = 0; i < std::min(10, VEC_SIZE); i++) {
        file << res[i] << "\n";
    }

    delete[] vec;
    for (int i = 0; i < VEC_SIZE; i++) {
        delete[] mat[i];
    }
    delete[] mat;
    delete[] res;

    return 0;
}