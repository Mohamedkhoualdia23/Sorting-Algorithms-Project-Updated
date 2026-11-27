#define _CRT_SECURE_NO_WARNINGS
#include "benchmark.h"
#include "sorting.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#ifdef _MSC_VER
#pragma comment(lib, "Psapi.lib")
#endif
static double current_peak_memory_mb(void)
{
    PROCESS_MEMORY_COUNTERS_EX pmc;
    HANDLE process = GetCurrentProcess();
    memset(&pmc, 0, sizeof(pmc));
    pmc.cb = sizeof(pmc);
    if (GetProcessMemoryInfo(process, (PROCESS_MEMORY_COUNTERS *)&pmc, sizeof(pmc)))
        return (double)pmc.PeakWorkingSetSize / (1024.0 * 1024.0);
    return -1.0;
}
static double elapsed_ms(clock_t start, clock_t end)
{
    return 1000.0 * (double)(end - start) / (double)CLOCKS_PER_SEC;
}
#else
#include <sys/resource.h>
static double current_peak_memory_mb(void)
{
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        #if defined(__APPLE__)
        return (double)usage.ru_maxrss / (1024.0 * 1024.0);
        #else
        return (double)usage.ru_maxrss / 1024.0;
        #endif
    }
    return -1.0;
}
static double elapsed_ms(clock_t start, clock_t end)
{
    return 1000.0 * (double)(end - start) / (double)CLOCKS_PER_SEC;
}
#endif

int benchmark_sort(const char *name, SortFunction sort_function,
                   const int input[], int n, int repetitions,
                   BenchmarkResult *result)
{
    int run, *work;
    double total = 0.0, peak = -1.0;
    int all_correct = 1;

    if (!input || !sort_function || !result || n <= 0 || repetitions <= 0) return 0;

    for (run = 0; run < repetitions; run++) {
        clock_t start, finish;
        double memory;
        work = copy_array(input, n);
        if (!work) return 0;

        start = clock();
        sort_function(work, n);
        finish = clock();

        total += elapsed_ms(start, finish);
        memory = current_peak_memory_mb();
        if (memory > peak) peak = memory;
        if (!is_sorted(work, n)) all_correct = 0;
        free(work);
    }

    result->name = name;
    result->average_time_ms = total / repetitions;
    result->peak_memory_mb = peak;
    result->correct = all_correct;
    return 1;
}

static void print_result(const BenchmarkResult *r, int n)
{
    printf("%-16s | %8d | %12.3f | %12.3f | %s\n",
           r->name, n, r->average_time_ms, r->peak_memory_mb,
           r->correct ? "PASS" : "FAIL");
}

void run_comparison_csv(const char *filename)
{
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const char *names[] = {"Bubble Sort", "Selection Sort", "Insertion Sort",
                           "Merge Sort", "Quick Sort"};
    SortFunction functions[] = {bubble_sort, selection_sort, insertion_sort,
                                merge_sort, quick_sort};
    FILE *file = fopen(filename, "w");
    int s, alg;

    if (!file) {
        printf("Could not create %s. Check that the results folder exists.\n", filename);
        return;
    }
    fprintf(file, "algorithm,array_size,input_type,average_time_ms,peak_process_working_set_mb,status\n");

    printf("\nCOMPARISON (5 repetitions; fixed seed = 12345)\n");
    printf("Quadratic algorithms are limited to 10,000 elements for practical runtime.\n");
    printf("%-16s | %8s | %12s | %12s | %s\n", "Algorithm", "Size", "Time (ms)", "Peak MB", "Check");
    printf("--------------------------------------------------------------------------\n");

    for (s = 0; s < 5; s++) {
        int n = sizes[s];
        int *data = create_random_array(n, 12345U, -100000, 100000);
        if (!data) {
            printf("Cannot allocate input of size %d.\n", n);
            continue;
        }
        for (alg = 0; alg < 5; alg++) {
            BenchmarkResult result;
            if (alg < 3 && n > 10000) continue;
            if (!benchmark_sort(names[alg], functions[alg], data, n, 5, &result)) continue;
            print_result(&result, n);
            fprintf(file, "\"%s\",%d,random,%.6f,%.6f,%s\n",
                    names[alg], n, result.average_time_ms, result.peak_memory_mb,
                    result.correct ? "PASS" : "FAIL");
        }
        free(data);
    }
    fclose(file);
    printf("\nCSV results saved to: %s\n", filename);
}
