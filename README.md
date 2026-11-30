# Matrix Multiplication Using OpenMP

## Overview

A C++ project comparing serial and parallel
matrix multiplication using OpenMP.

The project analyzes execution time, speedup,
parallel efficiency and correctness for
different matrix sizes.

## Technologies

- C++
- OpenMP
- GCC
- Ubuntu Linux
- Python
- Pandas
- Matplotlib

## Project Structure

- src/: C++ source programs
- results/: Benchmark CSV files
- graphs/: Performance graphs
- scripts/: Python graph generation
- docs/: Project report

## Compilation

g++ -O2 src/serial.cpp -o serial

g++ -O2 -fopenmp src/parallel.cpp -o parallel

g++ -O2 -fopenmp src/benchmark.cpp -o benchmark

## Run Serial

./serial 1024

## Run Parallel

./parallel 1024 2

## Run Benchmark

./benchmark

## Generate Graphs

python3 scripts/plot_results.py

## Performance Metrics

- Execution Time
- Speedup
- Parallel Efficiency
- Correctness

## Execution Environment

Ubuntu Linux 24.04
GCC Compiler
OpenMP

## Author
Utkarsha Pawar
