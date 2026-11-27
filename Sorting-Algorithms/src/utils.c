#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

static unsigned int next_random(unsigned int *state)
{
    unsigned int x = *state;
    if (x == 0) x = 2463534242U;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int *create_random_array(int n, unsigned int seed, int min_value, int max_value)
{
    int *a, i;
    unsigned int state = seed;
    unsigned int range = (unsigned int)((long long)max_value - min_value + 1LL);
    if (n <= 0 || range == 0) return NULL;
    a = (int *)malloc((size_t)n * sizeof(int));
    if (!a) return NULL;
    for (i = 0; i < n; i++)
        a[i] = min_value + (int)(next_random(&state) % range);
    return a;
}

int *copy_array(const int source[], int n)
{
    int *copy;
    if (n <= 0) return NULL;
    copy = (int *)malloc((size_t)n * sizeof(int));
    if (!copy) return NULL;
    for (int i = 0; i < n; i++) copy[i] = source[i];
    return copy;
}

void print_array(const int a[], int n)
{
    int i, limit = n < 50 ? n : 50;
    for (i = 0; i < limit; i++) printf("%d ", a[i]);
    if (n > limit) printf("... (%d elements)", n);
    printf("\n");
}

int is_sorted(const int a[], int n)
{
    int i;
    for (i = 1; i < n; i++) if (a[i - 1] > a[i]) return 0;
    return 1;
}

void fill_sorted(int a[], int n)
{
    for (int i = 0; i < n; i++) a[i] = i;
}

void fill_reverse_sorted(int a[], int n)
{
    for (int i = 0; i < n; i++) a[i] = n - i;
}

void fill_duplicate_data(int a[], int n, unsigned int seed)
{
    unsigned int state = seed;
    for (int i = 0; i < n; i++) a[i] = (int)(next_random(&state) % 10U);
}

int read_int(const char *prompt, int min_value, int max_value, int *value)
{
    char line[128], extra;
    long parsed;
    char *end;
    printf("%s", prompt);
    if (!fgets(line, sizeof(line), stdin)) return 0;
    parsed = strtol(line, &end, 10);
    if (end == line || (extra = *end, extra != '\n' && extra != '\0') ||
        parsed < min_value || parsed > max_value) {
        printf("Invalid input. Enter a number from %d to %d.\n", min_value, max_value);
        return 0;
    }
    *value = (int)parsed;
    return 1;
}
