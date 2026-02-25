#include "omp.h"
#include "iostream"
#include "chrono"
#include <fstream>
#include <vector>

double integrate_omp(double a, double b, double (*f)(double), int nsteps, int num_threads) {
    omp_set_num_threads(num_threads);
    double result_sum = 0.0;
    double h = (b - a) / nsteps;

    #pragma omp parallel
    {
        double local_sum = 0.0;

        #pragma omp for
        for (int i = 0; i < nsteps; i++) {
            double x = a + (i + 0.5) * h;
            local_sum += f(x) * h;
        }

        #pragma omp atomic
        result_sum += local_sum;
    }

    return result_sum;
}

double f(double x) {
    return 4.0 / (1.0 + x * x);
}

int main() {
    const int nsteps = 40000000;
    const double a = 0.0;
    const double b = 1.0;
    
    std::vector<int> thread_counts = {1, 2, 4, 7, 8, 16, 20, 40};
    
    std::ofstream csv_file("results2.csv");
    csv_file << "threads,time_ms\n";
    
    for (int threads : thread_counts) {
        
        integrate_omp(a, b, f, nsteps / 100, threads);
        
        auto start = std::chrono::high_resolution_clock::now();
        double result = integrate_omp(a, b, f, nsteps, threads);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        csv_file << threads << "," << time_ms << "\n";
    }
    
    csv_file.close();
    
    return 0;
}