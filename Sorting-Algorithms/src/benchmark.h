#ifndef BENCHMARK_H
#define BENCHMARK_H

typedef void (*SortFunction)(int[], int);

typedef struct {
    const char *name;
    double average_time_ms;
    double peak_memory_mb;
    int correct;
} BenchmarkResult;

int benchmark_sort(const char *name, SortFunction sort_function,
                   const int input[], int n, int repetitions,
                   BenchmarkResult *result);
void run_comparison_csv(const char *filename);

#endif
