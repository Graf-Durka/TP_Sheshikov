#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <fstream>

void mult_fun_omp(int vec_size, int num_threads, std::ofstream& csv_file) {

    double *vec = new double[vec_size];
    double **mat = new double*[vec_size];
    double *res = new double[vec_size]();

    auto start_total = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < vec_size; i++) {
        vec[i] = i;
    }

    std::vector<std::thread> workers;

    auto mult_fun = [&](int t_idx) {

        int rows_per_thread = vec_size / num_threads;
        int start = t_idx * rows_per_thread;
        int end = (t_idx == num_threads - 1) ? vec_size : (t_idx + 1) * rows_per_thread;

        for (int i = start; i < end; i++) {
            mat[i] = new double[vec_size];
            for (int k = 0; k < vec_size; k++) {
                mat[i][k] = i + k;
            }
        }

        for (int i = start; i < end; i++) {
            double sum = 0.0;
            for (int k = 0; k < vec_size; k++) {
                sum += mat[i][k] * vec[k];
            }
            res[i] = sum;
        }
    };

    for (int i = 0; i < num_threads; i++) {
        workers.emplace_back(mult_fun, i);
    }

    for (auto& t : workers) {
        if (t.joinable()) {
            t.join();
        }
    } 

    auto end_total = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_total - start_total);

    csv_file << vec_size << "," << num_threads << "," << duration.count() << "\n";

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

    std::ofstream csv_file("results.csv");
    csv_file << "size,threads,total_time_ms\n";

    for (int size : sizes) {
        for (int threads : thread_counts) {
            std::cout << "Running: Size " << size << " with " << threads << " threads\n";
            mult_fun_omp(size, threads, csv_file);
        }
    }

    return 0;
}