#include "sorting.h"
#include "utils.h"
#include "benchmark.h"
#include <stdio.h>
#include <stdlib.h>

#define REPETITIONS 5
#define MAX_ARRAY_SIZE 1000000

static const char *algorithm_names[] = {
    "Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", "Quick Sort"
};
static SortFunction algorithm_functions[] = {
    bubble_sort, selection_sort, insertion_sort, merge_sort, quick_sort
};

static void run_single_algorithm(int choice)
{
    int n, input_mode, i, *data;
    char prompt[100];
    BenchmarkResult result;

    snprintf(prompt, sizeof(prompt), "Enter array size (1-%d): ", MAX_ARRAY_SIZE);
    if (!read_int(prompt, 1, MAX_ARRAY_SIZE, &n)) return;

    printf("\nChoose input method:\n");
    printf("1. Manual input\n");
    printf("2. Generate random numbers\n");
    if (!read_int("Your choice: ", 1, 2, &input_mode)) return;

    if (input_mode == 2) {
        data = create_random_array(n, 12345U, -100000, 100000);
    } else {
        data = (int *)malloc((size_t)n * sizeof(int));
        if (data) {
            printf("Enter %d integers (one value at a time):\n", n);
            for (i = 0; i < n; i++) {
                snprintf(prompt, sizeof(prompt), "Element %d: ", i + 1);
                if (!read_int(prompt, -1000000000, 1000000000, &data[i])) {
                    free(data);
                    return;
                }
            }
        }
    }

    if (!data) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("\nInput preview: ");
    print_array(data, n);

    if (benchmark_sort(algorithm_names[choice - 1], algorithm_functions[choice - 1],
                       data, n, REPETITIONS, &result)) {
        printf("\nAlgorithm: %s\n", result.name);
        printf("Array size: %d\n", n);
        printf("Input method: %s\n", input_mode == 1 ? "Manual" : "Random (fixed seed 12345)");
        printf("Average execution time (%d runs): %.3f ms\n",
               REPETITIONS, result.average_time_ms);
        printf("Peak process working set: %.3f MB\n", result.peak_memory_mb);
        printf("Sorted correctly: %s\n", result.correct ? "YES" : "NO");
    } else {
        printf("Benchmark failed.\n");
    }
    free(data);
}

static void show_menu(void)
{
    printf("\n========== SORTING ALGORITHMS ==========\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("4. Merge Sort\n");
    printf("5. Quick Sort\n");
    printf("6. Compare all algorithms (several sizes)\n");
    printf("7. Big array example (100,000 elements; Merge and Quick)\n");
    printf("0. Exit\n");
}

static void run_big_array(void)
{
    const int n = 100000;
    int *data = create_random_array(n, 12345U, -1000000, 1000000);
    BenchmarkResult result;
    if (!data) {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("\nBIG ARRAY: %d random integers, fixed seed 12345\n", n);
    printf("%-16s | %12s | %12s | %s\n", "Algorithm", "Time (ms)", "Peak MB", "Check");
    if (benchmark_sort("Merge Sort", merge_sort, data, n, REPETITIONS, &result))
        printf("%-16s | %12.3f | %12.3f | %s\n", result.name,
               result.average_time_ms, result.peak_memory_mb, result.correct ? "PASS" : "FAIL");
    if (benchmark_sort("Quick Sort", quick_sort, data, n, REPETITIONS, &result))
        printf("%-16s | %12.3f | %12.3f | %s\n", result.name,
               result.average_time_ms, result.peak_memory_mb, result.correct ? "PASS" : "FAIL");
    free(data);
}

int main(void)
{
    int choice = -1;
    do {
        show_menu();
        if (!read_int("Your choice: ", 0, 7, &choice)) continue;
        if (choice >= 1 && choice <= 5) run_single_algorithm(choice);
        else if (choice == 6) run_comparison_csv("results/comparison.csv");
        else if (choice == 7) run_big_array();
        else if (choice == 0) printf("Goodbye!\n");
    } while (choice != 0);
    return 0;
}
