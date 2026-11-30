# Performance Analysis of Matrix Multiplication
# Using Serial and Parallel Programming with OpenMP

## 1. Introduction

Matrix multiplication is an important computational
operation used in scientific computing, engineering,
machine learning and image processing.

This project compares serial matrix multiplication
with parallel matrix multiplication using OpenMP.

## 2. Problem Statement

To analyze the performance difference between
serial and parallel matrix multiplication for
different matrix sizes and thread counts.

## 3. Objectives

- Implement serial matrix multiplication.
- Implement parallel matrix multiplication using OpenMP.
- Compare execution time.
- Calculate speedup and efficiency.
- Analyze the effect of matrix size and threads.

## 4. Technologies

- Ubuntu Linux 24.04
- C++
- GCC Compiler
- OpenMP
- Python
- Pandas
- Matplotlib

## 5. Methodology

Two input matrices are generated using identical
initialization rules for both implementations.

The serial implementation uses nested loops.

The parallel implementation uses OpenMP to
distribute rows among multiple threads.

Both implementations are tested for correctness.

## 6. Experimental Setup

Execution Environment: Local Linux Computer

Compiler: GCC

Optimization: -O2

Parallel Framework: OpenMP

Matrix Sizes: 256, 512, 1024, 2048

Thread Counts: 1 and 2

Repetitions: 5 measured runs after warm-up

## 7. Performance Analysis

Insert the actual execution-time results here.

Include:
- Serial execution time
- Parallel execution time
- Speedup
- Parallel efficiency

## 8. Results and Discussion

Insert the actual performance graphs.

Discuss how matrix size and thread count
affect execution time and performance.

## 9. Conclusion

The project demonstrates serial and parallel
matrix multiplication and evaluates the effect
of OpenMP multithreading on computational performance.

## 10. Future Scope

- OpenMP scheduling comparisons
- Matrix blocking and cache optimization
- MPI-based distributed matrix multiplication
- CUDA-based GPU acceleration
- Scalability experiments
