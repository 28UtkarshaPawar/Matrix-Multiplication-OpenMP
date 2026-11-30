Performance Analysis of Matrix Multiplication Using Serial and Parallel Programming with OpenMP

1. Project Overview
This project studies the performance of matrix multiplication using two approaches:
Serial programming: Matrix multiplication is performed using a single execution thread.
Parallel programming: Matrix multiplication is divided across multiple threads using OpenMP.
The main purpose is to compare execution time and understand how parallel programming can improve computational performance.

2. Objectives
Implement matrix multiplication using serial C++ programming.
Implement matrix multiplication using OpenMP.
Measure execution time for different matrix sizes.
Compare serial and parallel execution times.
Calculate speedup and parallel efficiency.
Verify that serial and parallel implementations produce the same result.
Display the performance comparison using graphs.

3. Technologies Used
Technology	Purpose
C++     	Implement matrix multiplication
OpenMP  	Parallel execution using multiple threads
GCC (g++)	Compile C++ programs
Ubuntu Linux 24.04	Development and execution environment
Python 3	Generate performance graphs
Pandas  	Read benchmark results from CSV
Matplotlib	Plot performance graphs
Git and GitHub	Version control and project hosting

4. Project Structure
Matrix-Multiplication-OpenMP/
│
├── src/
│   ├── serial.cpp
│   ├── parallel.cpp
│   └── benchmark.cpp
│
├── results/
│   └── benchmark.csv
│
├── graphs/
│   ├── execution_time.png
│   ├── speedup.png
│   └── efficiency.png
│
├── scripts/
│   └── plot_results.py
│
├── docs/
│   └── project_report.md
│
├── README.md
└── .gitignore

5. How the Project Works
Serial Matrix Multiplication
The serial program performs matrix multiplication using nested loops. Each part of the calculation is executed one after another using a single thread.

Parallel Matrix Multiplication Using OpenMP
The parallel program uses the OpenMP directive:

#pragma omp parallel for schedule(static)
This directive distributes iterations of the outer loop among multiple threads. Each thread calculates a portion of the resulting matrix.

Benchmarking
The benchmark program:

Tests multiple matrix sizes.
Measures serial execution time.
Measures OpenMP execution time with different thread counts.
Repeats measurements and uses the median time to reduce the effect of occasional timing variation.
Checks whether serial and parallel results match.
Saves the measurements and performance metrics in results/benchmark.csv.

6. Compilation
Open a terminal in the project directory:

cd ~/Matrix-Multiplication-OpenMP
Compile the serial program:

g++ -O2 src/serial.cpp -o serial
Compile the OpenMP program:

g++ -O2 -fopenmp src/parallel.cpp -o parallel
Compile the benchmark program:

g++ -O2 -fopenmp src/benchmark.cpp -o benchmark

7. Run the Programs
Run Serial Matrix Multiplication
The following command runs the serial program with a matrix size of 1024 × 1024:

./serial 1024
Run Parallel Matrix Multiplication
The following command runs the parallel program with a matrix size of 1024 × 1024 using 2 threads:

./parallel 1024 2
The parallel program accepts two arguments:

First argument: matrix size.
Second argument: number of OpenMP threads.
Run the Benchmark
./benchmark
The benchmark runs the configured matrix sizes and thread counts and writes the measured results to:

results/benchmark.csv
Use the actual measurements produced on your computer when discussing performance. Results can vary depending on the processor, system load, compiler, and other factors.

8. Generate Performance Graphs
Install the required Python packages if they are not already installed:

python3 -m pip install pandas matplotlib
Run the graph-generation script:

python3 scripts/plot_results.py
The script reads results/benchmark.csv and saves the performance graphs in the graphs/ directory.

9. Performance Analysis
The project uses the following metrics:

Execution Time
The time taken by the program to complete matrix multiplication. A lower execution time indicates faster completion.

Speedup
Speedup measures how much faster the parallel program is compared with the serial program.

Speedup = Serial Execution Time / Parallel Execution Time
Parallel Efficiency
Parallel efficiency indicates how effectively the available threads are being used.

Parallel Efficiency (%) = (Speedup / Number of Threads) × 100
Correctness
The benchmark compares the serial and parallel result matrices. A result is marked PASS when the values match within the comparison tolerance.

10. Performance Graphs
The graphs below are generated from the benchmark results. They will appear on GitHub after the corresponding image files have been created and pushed to the repository.

Execution Time Comparison
[Image: Execution Time Comparison]

Speedup Analysis
[Image: Speedup Analysis]

Parallel Efficiency
[Image: Parallel Efficiency]

11. Execution Environment
Item	                Configuration
Operating System	Ubuntu Linux 24.04
Programming Language	C++
Compiler	        GCC (g++)
Parallel Programming Model	OpenMP
Optimization Flag	-O2
Logical CPUs available	 2
Matrix sizes    	256, 512, 1024, 2048
Thread counts	        1 and 2
Benchmark repetitions	5
Note: The processor model can be checked using lscpu. Add the exact CPU model and any other relevant hardware details to your project report.

12. How to Upload or Update the Project on GitHub
After creating a GitHub repository and connecting it to this local project, use:

git add .
git commit -m "Add OpenMP matrix multiplication project and results"
git push
Make sure the generated graph images are present inside the graphs/ directory. GitHub displays the images in this README using the relative paths shown above.

13. Future Scope
Test the program with larger matrix sizes.
Compare different OpenMP scheduling strategies.
Experiment with more threads on a system that has more CPU cores.
Implement cache blocking to improve memory performance.
Compare OpenMP with MPI or GPU-based matrix multiplication.

14. Author
Utkarsha Pawar
