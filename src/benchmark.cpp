#include<algorithm>
#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <omp.h>

using namespace std;
using namespace chrono;

using Matrix = vector<vector<double>>;

Matrix createMatrix(int n, int seed) {
    Matrix A(n, vector<double>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = ((i + j + seed) % 10) + 1;
        }
    }

    return A;
}

Matrix serialMultiply(const Matrix& A,
                      const Matrix& B, int n) {

    Matrix C(n, vector<double>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return C;
}

Matrix parallelMultiply(const Matrix& A,
                        const Matrix& B,
                        int n, int threads) {

    Matrix C(n, vector<double>(n, 0));

    omp_set_dynamic(0);
    omp_set_num_threads(threads);

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return C;
}

bool verify(const Matrix& A, const Matrix& B, int n) {

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            if (fabs(A[i][j] - B[i][j]) > 1e-8) {
                return false;
            }
        }
    }

    return true;
}

double measureSerial(const Matrix& A,
                     const Matrix& B, int n) {

    auto start = steady_clock::now();

    Matrix C = serialMultiply(A, B, n);

    auto stop = steady_clock::now();

    return duration<double>(stop - start).count();
}

double measureParallel(const Matrix& A,
                       const Matrix& B,
                       int n, int threads) {

    auto start = steady_clock::now();

    Matrix C = parallelMultiply(A, B, n, threads);

    auto stop = steady_clock::now();

    return duration<double>(stop - start).count();
}

double median(vector<double> times) {

    sort(times.begin(), times.end());

    int m = times.size();

    if (m % 2 == 0) {
        return (times[m / 2 - 1] + times[m / 2]) / 2.0;
    }

    return times[m / 2];
}

int main() {

    vector<int> sizes = {256, 512, 1024, 2048};
    vector<int> threadCounts = {1, 2};

    const int repetitions = 5;

    ofstream file("results/benchmark.csv");

    if (!file.is_open()) {
        cerr << "Cannot open results/benchmark.csv\n";
        return 1;
    }

    file << "Matrix_Size,Threads,Serial_Time,"
         << "Parallel_Time,Speedup,Efficiency,Correctness\n";

    cout << fixed << setprecision(6);

    for (int n : sizes) {

        cout << "\nMatrix: " << n << " x " << n << endl;

        Matrix A = createMatrix(n, 1);
        Matrix B = createMatrix(n, 2);

        Matrix serialResult = serialMultiply(A, B, n);

        vector<double> serialTimes;
        vector<double> parallelTimes;

        // Warm-up runs
        measureSerial(A, B, n);
        measureParallel(A, B, n, 1);

        // Measure serial execution
        for (int r = 0; r < repetitions; r++) {
            serialTimes.push_back(measureSerial(A, B, n));
        }

        double serialTime = median(serialTimes);

        for (int threads : threadCounts) {

            parallelTimes.clear();

            // Warm-up
            measureParallel(A, B, n, threads);

            // Measure parallel execution
            for (int r = 0; r < repetitions; r++) {
                parallelTimes.push_back(
                    measureParallel(A, B, n, threads)
                );
            }

            double parallelTime = median(parallelTimes);

            Matrix parallelResult =
                parallelMultiply(A, B, n, threads);

            bool correct = verify(
                serialResult, parallelResult, n
            );

            double speedup = serialTime / parallelTime;

            double efficiency =
                (speedup / threads) * 100.0;

            cout << "\nThreads: " << threads << endl;
            cout << "Serial Time: " << serialTime << " sec\n";
            cout << "Parallel Time: " << parallelTime << " sec\n";
            cout << "Speedup: " << speedup << endl;
            cout << "Efficiency: " << efficiency << "%\n";
            cout << "Correctness: "
                 << (correct ? "PASS" : "FAIL") << endl;

            file << n << ","
                 << threads << ","
                 << serialTime << ","
                 << parallelTime << ","
                 << speedup << ","
                 << efficiency << ","
                 << (correct ? "PASS" : "FAIL") << "\n";
        }
    }

    file.close();

    cout << "\nAll experiments completed!\n";
    cout << "Results saved in results/benchmark.csv\n";

    return 0;
}
