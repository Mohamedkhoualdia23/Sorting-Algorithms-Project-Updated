# Sorting Algorithms Analysis and Performance Comparison

<p align="center">

**A Comparative Study of Five Sorting Algorithms Using C**

**Université Badji Mokhtar Annaba**

</p>

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Project Objectives](#2-project-objectives)
3. [Algorithms Implemented](#3-algorithms-implemented)
4. [Algorithm Complexity Analysis](#4-algorithm-complexity-analysis)
5. [Project Features](#5-project-features)
6. [Project Architecture](#6-project-architecture)
7. [Technologies and Development Environment](#7-technologies-and-development-environment)
8. [Installation and Compilation](#8-installation-and-compilation)
9. [How to Use the Program](#9-how-to-use-the-program)
10. [Testing and Validation](#10-testing-and-validation)
11. [Performance Benchmark](#11-performance-benchmark)
12. [Results Analysis](#12-results-analysis)
13. [Memory Considerations](#13-memory-considerations)
14. [Conclusion](#14-conclusion)
15. [Author](#15-author)

---

# 1. Project Overview

This project focuses on the implementation, analysis, and performance comparison of five fundamental sorting algorithms using the C programming language.

Sorting is one of the most important operations in computer science. It consists of arranging a collection of elements in a specific order, usually ascending or descending.

The purpose of this project is not only to implement different sorting techniques, but also to study their behavior, evaluate their execution times, and understand how their performance changes as the input size increases.

The project provides an interactive console application that allows users to select sorting algorithms, enter their own data, generate random arrays, and perform performance benchmarks.

The five implemented algorithms are:

- Bubble Sort
- Selection Sort
- Insertion Sort
- Merge Sort
- Quick Sort

The project also includes testing functionality and CSV output for benchmark results.

---

# 2. Project Objectives

The main objectives of this project are:

- Understand the fundamental concepts of sorting algorithms.
- Implement different sorting algorithms using the C programming language.
- Compare algorithms with different theoretical complexities.
- Analyze best-case, average-case, and worst-case time complexity.
- Evaluate execution time using different array sizes.
- Test algorithms with manually entered and randomly generated data.
- Verify the correctness of the sorting operations.
- Investigate the performance of algorithms on large arrays.
- Record benchmark results in a structured CSV file.
- Develop practical experience in modular programming and project organization.

---

# 3. Algorithms Implemented

## 3.1 Bubble Sort

**Description:**

Bubble Sort is a simple comparison-based sorting algorithm. It repeatedly compares adjacent elements and swaps them when they are in the wrong order.

During each pass, the largest unsorted element moves toward the end of the array.

**How it works:**

1. Start from the first element.
2. Compare two adjacent elements.
3. Swap them if the first element is greater than the second.
4. Continue until the end of the unsorted section.
5. Repeat the process until the array is sorted.

**Example:**

```text
Original:  5  3  8  1  2

Pass 1:    3  5  1  2  8
Pass 2:    3  1  2  5  8
Pass 3:    1  2  3  5  8

Sorted:    1  2  3  5  8
```

**Characteristics:**

- Easy to understand and implement.
- Uses adjacent comparisons and swaps.
- Generally inefficient for large arrays.
- An optimized implementation can stop early when no swaps occur.

## 3.2 Selection Sort

**Description:**

Selection Sort divides the array into a sorted section and an unsorted section.

At each iteration, it searches for the smallest element in the unsorted section and places it at the beginning of that section.

**How it works:**

1. Assume the first unsorted element is the minimum.
2. Search the remaining elements for a smaller value.
3. Update the minimum position when necessary.
4. Swap the minimum element with the first unsorted element.
5. Repeat until all elements are sorted.

**Example:**

```text
Original:  5  3  8  1  2

Pass 1:    1  3  8  5  2
Pass 2:    1  2  8  5  3
Pass 3:    1  2  3  5  8

Sorted:    1  2  3  5  8
```

**Characteristics:**

- Performs a predictable number of comparisons.
- Uses relatively few swaps.
- Has quadratic time complexity in all cases.
- Can be inefficient for large datasets.

## 3.3 Insertion Sort

**Description:**

Insertion Sort builds the sorted array one element at a time.

Each new element is compared with the elements before it and inserted into its correct position.

**How it works:**

1. Consider the first element as already sorted.
2. Select the next element as the key.
3. Compare the key with previous elements.
4. Shift larger elements one position to the right.
5. Insert the key into its correct position.
6. Continue until the entire array is sorted.

**Example:**

```text
Original:  5  3  8  1  2

Step 1:    3  5  8  1  2
Step 2:    3  5  8  1  2
Step 3:    1  3  5  8  2
Step 4:    1  2  3  5  8

Sorted:    1  2  3  5  8
```

**Characteristics:**

- Simple and efficient for small arrays.
- Performs well when the input is already nearly sorted.
- Requires no additional array in its standard implementation.
- Can become inefficient for large, randomly ordered arrays.

## 3.4 Merge Sort

**Description:**

Merge Sort is a divide-and-conquer algorithm.

It divides the original array into smaller subarrays, sorts each subarray recursively, and then merges the sorted subarrays into a single sorted array.

**How it works:**

1. Divide the array into two halves.
2. Recursively sort the left half.
3. Recursively sort the right half.
4. Merge both sorted halves.
5. Continue until the complete array is sorted.

**Example:**

```text
Original Array:

       5  3  8  1  2  7  4  6

             Divide

       5  3  8  1 | 2  7  4  6

          Divide again

       5  3 | 8  1 | 2  7 | 4  6

             Merge

       3  5 | 1  8 | 2  7 | 4  6

          Merge again

       1  3  5  8 | 2  4  6  7

          Final Merge

       1  2  3  4  5  6  7  8
```

**Characteristics:**

- Uses the divide-and-conquer technique.
- Provides O(n log n) time complexity in all cases.
- Requires additional memory for merging in its standard array implementation.
- Suitable for sorting large datasets.

## 3.5 Quick Sort

**Description:**

Quick Sort is another divide-and-conquer sorting algorithm.

It selects a pivot element and rearranges the array so that smaller elements are placed on one side of the pivot and larger elements on the other side.

The same process is then applied recursively to the resulting partitions.

**How it works:**

1. Select a pivot element.
2. Partition the array around the pivot.
3. Place smaller elements before the pivot and larger elements after it.
4. Recursively sort the left partition.
5. Recursively sort the right partition.
6. Continue until the partitions contain one element or fewer.

**Example:**

```text
Original:  5  3  8  1  2  7  4

After partitioning around a pivot:

           3  1  2 | 4 | 8  7  5

After recursive sorting:

           1  2  3 | 4 | 5  7  8

Sorted:    1  2  3  4  5  7  8
```

**Characteristics:**

- Uses the divide-and-conquer technique.
- Often performs very well in practice.
- Has an average time complexity of O(n log n).
- Its worst-case complexity is O(n²).
- Performance depends partly on pivot selection.

---

# 4. Algorithm Complexity Analysis

The following table presents the theoretical time complexity of the five algorithms.

| Algorithm | Best Case | Average Case | Worst Case |
|---|---|---|---|
| Bubble Sort | O(n)* | O(n²) | O(n²) |
| Selection Sort | O(n²) | O(n²) | O(n²) |
| Insertion Sort | O(n) | O(n²) | O(n²) |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) |

*Bubble Sort achieves O(n) best-case complexity when an early-termination optimization is used.*

### Auxiliary Space Complexity

| Algorithm | Typical Auxiliary Space |
|---|---|
| Bubble Sort | O(1) |
| Selection Sort | O(1) |
| Insertion Sort | O(1) |
| Merge Sort | O(n) |
| Quick Sort | O(log n) average recursion stack; O(n) worst case |

These are the usual theoretical complexities for standard implementations. Actual memory usage can depend on implementation details.

---

# 5. Project Features

The application provides the following functionality:

### Sorting Operations

- Select one of the five sorting algorithms.
- Sort manually entered arrays.
- Generate random arrays for sorting.
- Display the original array.
- Display the resulting sorted array.
- Verify whether the output is correctly sorted.

### Performance Evaluation

- Compare execution times between algorithms.
- Run benchmarks using different input sizes.
- Perform large-array tests with 100,000 elements.
- Record performance information.
- Export comparison results to CSV.

### Program Organization

- Separate source files for sorting, benchmarking, and utility functions.
- Header files for function declarations.
- A dedicated tests directory.
- A results directory for benchmark output.

---

# 6. Project Architecture

The project is organized into separate directories to make the code easier to understand, maintain, and extend.

```text
Sorting-Algorithms-Project/
│
├── src/
│   ├── main.c
│   ├── sorting.c
│   ├── sorting.h
│   ├── benchmark.c
│   ├── benchmark.h
│   ├── utils.c
│   └── utils.h
│
├── tests/
│   └── tests.c
│
├── results/
│   └── comparison.csv
│
├── README.md
└── .gitignore
```

### Source Code Description

| File | Responsibility |
|---|---|
| `main.c` | Main program and user interaction |
| `sorting.c` | Sorting algorithm implementations |
| `sorting.h` | Sorting function declarations |
| `benchmark.c` | Performance measurement and benchmarking |
| `benchmark.h` | Benchmark function declarations |
| `utils.c` | Utility and supporting functions |
| `utils.h` | Utility function declarations |
| `tests.c` | Sorting correctness tests |
| `comparison.csv` | Stored benchmark results |

---

# 7. Technologies and Development Environment

The project was developed using the following technologies:

| Technology | Purpose |
|---|---|
| C | Main programming language |
| GCC | C compiler |
| MSYS2 UCRT64 | GCC development environment |
| Visual Studio Code | Code editor |
| Git | Version control |
| GitHub | Source code hosting |
| CSV | Benchmark result storage |

### System Environment

- Operating System: Windows 11
- Compiler: GCC
- Language Standard: C11
- Compilation Optimization: `-O2`

---

# 8. Installation and Compilation

## Prerequisites

Before compiling the project, make sure you have:

- Windows 11 or a compatible operating system.
- GCC installed and accessible through PATH.
- Visual Studio Code or another code editor.
- The project source files.

## Step 1: Clone the Repository

```bash
git clone https://github.com/Mohamedkhoualdia23/Sorting-Algorithms-Project-Updated.git
```

## Step 2: Open the Project

Open the project folder in Visual Studio Code.

## Step 3: Open the Terminal

Open the integrated terminal in VS Code and make sure you are in the project root directory.

## Step 4: Compile the Program

```bash
gcc -std=c11 -Wall -Wextra -O2 src/main.c src/sorting.c src/benchmark.c src/utils.c -o SortingAlgorithms.exe -lpsapi
```

## Step 5: Execute the Program

```powershell
.\SortingAlgorithms.exe
```

If compilation is successful, the executable file `SortingAlgorithms.exe` will be created in the project directory.

---

# 9. How to Use the Program

After launching the executable, the program displays an interactive menu.

The user can select the desired operation using the corresponding menu number.

### Manual Input

The manual input option allows the user to enter the number of elements and then provide the array values.

**Example:**

```text
Enter array size: 5

Enter elements:
9 3 7 1 5
```

The program performs the selected sorting operation and displays the sorted result.

```text
Original Array:
9 3 7 1 5

Sorted Array:
1 3 5 7 9
```

### Random Input

The random input option generates an array automatically.

This is useful for testing sorting algorithms without manually entering every element.

### Benchmark Mode

The benchmark mode executes performance tests using different array sizes and compares the execution times of the algorithms.

### Large Array Test

The large-array test evaluates the performance of selected algorithms using 100,000 elements.

---

# 10. Testing and Validation

Correctness is an essential part of evaluating a sorting algorithm.

A sorting algorithm must not only be fast; it must also produce the correct result.

The project includes tests to verify sorting correctness.

The validation process checks that:

- The output array is in ascending order.
- The sorting operation produces the expected result.
- The algorithms pass the implemented correctness checks.

The project also performs benchmark operations to evaluate execution time under different input sizes.

**Testing status:** All five algorithms passed the correctness checks during the recorded project tests.

---

# 11. Performance Benchmark

This section presents the experimental results obtained by running the program on the development computer.

The algorithms were compared using three different array sizes:

- 1,000 elements
- 5,000 elements
- 10,000 elements

### 11.1 Execution Time Comparison

| Algorithm | 1,000 Elements | 5,000 Elements | 10,000 Elements |
|---|---:|---:|---:|
| Bubble Sort | 0.6 ms | 8.8 ms | 34.8 ms |
| Selection Sort | 0.6 ms | 10.6 ms | 44.2 ms |
| Insertion Sort | 0.2 ms | 1.8 ms | 7.0 ms |
| Merge Sort | 0.0 ms | 0.2 ms | 0.6 ms |
| Quick Sort | 0.0 ms | 0.0 ms | 0.4 ms |

**Important:** These are the recorded measurements from the project tests. Results can vary depending on hardware, compiler optimization, input distribution, and system activity. A displayed value of 0.0 ms means the measured duration was below the displayed precision; it does not mean that execution took literally zero time.

### 11.2 Large Array Experiment

A separate experiment was performed using an array containing 100,000 elements.

The objective was to evaluate the behavior of the more efficient algorithms when processing a larger dataset.

| Algorithm | Array Size | Recorded Memory Information |
|---|---:|---:|
| Merge Sort | 100,000 | 6.5 MB |
| Quick Sort | 100,000 | 6.5 MB |

The recorded process memory information represents the process peak working set reported during the test. It should not be interpreted as the exact additional memory consumed by each individual algorithm.

The execution times are recorded separately in the project's benchmark results.

### 11.3 CSV Results

The project stores benchmark information in:

```text
results/comparison.csv
```

The CSV file contains fields for:

- Algorithm name
- Array size
- Input type
- Average execution time
- Peak process working set
- Correctness check

This makes it possible to inspect and compare benchmark results using spreadsheet software such as Microsoft Excel.

---

# 12. Results Analysis

The experimental results provide several observations.

### Bubble Sort

Bubble Sort becomes significantly slower as the array size increases. This behavior is consistent with its quadratic average and worst-case complexity.

### Selection Sort

Selection Sort also demonstrates quadratic behavior. Its execution time increases considerably with larger arrays.

### Insertion Sort

Insertion Sort performs better than Bubble Sort and Selection Sort in the recorded tests. It is particularly useful for small or nearly sorted datasets.

### Merge Sort

Merge Sort demonstrates strong performance with larger arrays because its time complexity is O(n log n). Its standard implementation requires additional memory for merging.

### Quick Sort

Quick Sort also demonstrates strong performance in the recorded benchmarks. Its average-case complexity is O(n log n), although its worst-case complexity is O(n²).

### Overall Comparison

Based on the recorded measurements, Merge Sort and Quick Sort are the fastest algorithms among the five tested algorithms for the larger input sizes.

However, the best algorithm depends on the input data, implementation, memory requirements, and application context.

---

# 13. Memory Considerations

Memory usage is another important factor when comparing sorting algorithms.

Bubble Sort, Selection Sort, and Insertion Sort generally operate in place and require constant auxiliary memory.

Merge Sort generally requires additional memory proportional to the input size when implemented with temporary arrays.

Quick Sort uses recursion and therefore requires stack memory. Its average recursion depth is logarithmic, but its worst-case recursion depth can become linear.

The project records process memory information during large-array testing to provide an additional performance metric.

---

# 14. Conclusion

This project provided a practical study of five important sorting algorithms using the C programming language.

Through implementation, testing, and performance benchmarking, it demonstrated that sorting algorithms can have significantly different performance characteristics even when they produce the same final result.

The experimental results showed that:

- Bubble Sort and Selection Sort become inefficient with larger arrays.
- Insertion Sort can perform well on small or nearly sorted inputs.
- Merge Sort provides predictable O(n log n) time complexity.
- Quick Sort can achieve excellent average-case performance.
- Benchmarking helps connect theoretical complexity with practical execution time.

Overall, this project improved practical understanding of algorithm design, complexity analysis, modular programming, memory considerations, and performance evaluation.

---

# 15. Author

**Student Name:** Khoualdia Mohamed Nour El Rahmen

**University:** Université Badji Mokhtar Annaba

**Project:** Sorting Algorithms Analysis and Performance Comparison

**Programming Language:** C

---

<p align="center">

**Developed as an individual academic project.**

</p>
