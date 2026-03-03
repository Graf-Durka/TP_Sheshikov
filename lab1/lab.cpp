#include <iostream>
#include <chrono>
#include <omp.h>
#include <fstream>
#include <cmath>

void solve_sor_v1(double **A, double *B, double *x, int N, int num_threads, double omega,
                  double tolerance = 1e-10, int max_iter = 50000) {
    omp_set_num_threads(num_threads);
    
    double error = 1.0;
    int iter = 0;
    
    while (error > tolerance && iter < max_iter) {
        error = 0.0;
        
        #pragma omp parallel for reduction(max:error)
        for (int i = 0; i < N; i++) {
            double sum = B[i];
            
            for (int j = 0; j < i; j++) {
                sum -= A[i][j] * x[j];
            }
            
            for (int j = i + 1; j < N; j++) {
                sum -= A[i][j] * x[j];
            }
            
            double x_new = sum / A[i][i];
            double x_old = x[i];
            
            x[i] = (1.0 - omega) * x_old + omega * x_new;
            
            double diff = fabs(x[i] - x_old);
            if (diff > error) error = diff;
        }
        
        iter++;
    }
}

void solve_sor_v2(double **A, double *B, double *x, int N, int num_threads, double omega,
                  double tolerance = 1e-10, int max_iter = 50000) {
    omp_set_num_threads(num_threads);
    
    double error = 1.0;
    int iter = 0;
    
    while (error > tolerance && iter < max_iter) {
        error = 0.0;
        
        #pragma omp parallel
        {
            double local_error = 0.0;
            
            #pragma omp for
            for (int i = 0; i < N; i++) {
                double sum = B[i];
                
                for (int j = 0; j < i; j++) {
                    sum -= A[i][j] * x[j];
                }
                
                for (int j = i + 1; j < N; j++) {
                    sum -= A[i][j] * x[j];
                }
                
                double x_new = sum / A[i][i];
                double x_old = x[i];
                
                x[i] = (1.0 - omega) * x_old + omega * x_new;
                
                double diff = fabs(x[i] - x_old);
                if (diff > local_error) local_error = diff;
            }
            
            #pragma omp critical
            {
                if (local_error > error) error = local_error;
            }
        }
        
        iter++;
    }
}

int main() {
    int N = 15000;
    double omega = 1.5;
    int max_threads = omp_get_max_threads();
    
    std::ofstream file("results.txt");
    
    double *B = new double[N];
    double **A = new double*[N];
    double *x = new double[N];
    
    for (int i = 0; i < N; i++) {
        A[i] = new double[N];
    }
    
    for (int i = 0; i < N; i++) {
        B[i] = N + 1;
        for (int j = 0; j < N; j++) {
            if (i == j) A[i][j] = 4.0;
            else A[i][j] = 0.5;
        }
    }
    
    file << "N = " << N << std::endl;
    file << "Threads\tV1_time(ms)\tV2_time(ms)\tSpeedup_V1\tSpeedup_V2\n";
    
    double base_time_v1 = 0, base_time_v2 = 0;
    
    for (int threads = 1; threads <= max_threads; threads++) {
        for (int i = 0; i < N; i++) x[i] = 0.0;
        
        auto start = std::chrono::high_resolution_clock::now();
        solve_sor_v1(A, B, x, N, threads, omega);
        auto end = std::chrono::high_resolution_clock::now();
        auto time_v1 = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        for (int i = 0; i < N; i++) x[i] = 0.0;
        
        start = std::chrono::high_resolution_clock::now();
        solve_sor_v2(A, B, x, N, threads, omega);
        end = std::chrono::high_resolution_clock::now();
        auto time_v2 = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        if (threads == 1) {
            base_time_v1 = time_v1;
            base_time_v2 = time_v2;
        }
        
        double speedup_v1 = base_time_v1 / time_v1;
        double speedup_v2 = base_time_v2 / time_v2;
        
        file << threads << "\t" << time_v1 << "\t\t" << time_v2 
             << "\t\t" << speedup_v1 << "\t\t" << speedup_v2 << std::endl;
    }
    
    file.close();
    
    for (int i = 0; i < N; i++) delete[] A[i];
    delete[] A;
    delete[] B;
    delete[] x;
    
    return 0;
}