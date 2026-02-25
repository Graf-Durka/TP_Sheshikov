#include <iostream>
#include <chrono>
#include <omp.h>
#include <fstream>
#include <vector>
#include <cmath>

void mult_fun_omp(int vec_size, int num_threads, std::ofstream& csv_file) {
    omp_set_num_threads(num_threads);
    
    auto start_total = std::chrono::high_resolution_clock::now();
    
    double *vec = new double[vec_size];
    double **mat = new double*[vec_size];
    double *res = new double[vec_size]();
    
    auto init_start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < vec_size; i++) {
        vec[i] = i;
    }

#pragma omp parallel
    {
        int num_threads = omp_get_num_threads();
        int thread_id = omp_get_thread_num();
        int rows_per_thread = vec_size / num_threads;
        int start = thread_id * rows_per_thread;
        int end = (thread_id == num_threads - 1) ? vec_size : (thread_id + 1) * rows_per_thread;
        
        for (int i = start; i < end; i++) {
            mat[i] = new double[vec_size];
            for (int k = 0; k < vec_size; k++) {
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
        int rows_per_thread = vec_size / num_threads;
        int start = thread_id * rows_per_thread;
        int end = (thread_id == num_threads - 1) ? vec_size : (thread_id + 1) * rows_per_thread;
        
        for (int i = start; i < end; i++) {
            double sum = 0.0;
            for (int k = 0; k < vec_size; k++) {
                sum += mat[i][k] * vec[k];
            }
            res[i] = sum;
        }
    }
    
    auto end_total = std::chrono::high_resolution_clock::now();
    
    auto init_duration = std::chrono::duration_cast<std::chrono::milliseconds>(init_end - init_start);
    auto mult_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_total - start_mult);
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_total - start_total);
    
    csv_file << vec_size << "," << num_threads << "," << total_duration.count() << "\n";
    
    delete[] vec;
    for (int i = 0; i < vec_size; i++) {
        delete[] mat[i];
    }
    delete[] mat;
    delete[] res;
}

int main() {
    std::vector<int> sizes = {20000, 40000};
    std::vector<int> thread_counts = {1, 2, 4, 7, 8, 16, 20, 40};

    
    std::ofstream csv_file("results1.csv");
    csv_file << "size,threads,total_time_ms\n";
    
    for (int size : sizes) {
        for (int threads : thread_counts) {
            mult_fun_omp(size, threads, csv_file);
        }
    }
    
    csv_file.close();
    std::cout << "Results saved to results.csv\n";
    
    return 0;
}