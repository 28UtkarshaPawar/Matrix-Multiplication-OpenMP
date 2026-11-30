#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <omp.h>

using namespace std;
using namespace chrono;

int main(int argc, char* argv[]) {

    int n = (argc > 1) ? atoi(argv[1]) : 512;
    int threads = (argc > 2) ? atoi(argv[2]) : 2;

    if (n <= 0 || threads <= 0) {
        cerr << "Invalid matrix size or thread count\n";
        return 1;
    }

    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> B(n, vector<double>(n));
    vector<vector<double>> C(n, vector<double>(n, 0));

    // Initialize matrices
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = (i + j) % 10 + 1;
            B[i][j] = (i * 2 + j) % 10 + 1;
        }
    }

    omp_set_dynamic(0);
    omp_set_num_threads(threads);

    auto start = high_resolution_clock::now();

    // Parallel multiplication
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    auto stop = high_resolution_clock::now();

    double elapsed = duration<double>(stop - start).count();

    cout << "Parallel Matrix Multiplication\n";
    cout << "Matrix Size: " << n << " x " << n << endl;
    cout << "Threads: " << threads << endl;
    cout << "Execution Time: " << elapsed << " seconds\n";
    cout << "Result C[0][0]: " << C[0][0] << endl;

    return 0;
}
