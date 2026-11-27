#include "sorting.h"
#include <stdlib.h>

static void swap_int(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

void bubble_sort(int a[], int n)
{
    int i, j, swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap_int(&a[j], &a[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void selection_sort(int a[], int n)
{
    int i, j, min_index;
    for (i = 0; i < n - 1; i++) {
        min_index = i;
        for (j = i + 1; j < n; j++) {
            if (a[j] < a[min_index]) min_index = j;
        }
        if (min_index != i) swap_int(&a[i], &a[min_index]);
    }
}

void insertion_sort(int a[], int n)
{
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

static void merge(int a[], int temp[], int left, int mid, int right)
{
    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];

    for (i = left; i <= right; i++) a[i] = temp[i];
}

static void merge_sort_recursive(int a[], int temp[], int left, int right)
{
    int mid;
    if (left >= right) return;
    mid = left + (right - left) / 2;
    merge_sort_recursive(a, temp, left, mid);
    merge_sort_recursive(a, temp, mid + 1, right);
    merge(a, temp, left, mid, right);
}

void merge_sort(int a[], int n)
{
    int *temp;
    if (n <= 1) return;
    temp = (int *)malloc((size_t)n * sizeof(int));
    if (temp == NULL) return;
    merge_sort_recursive(a, temp, 0, n - 1);
    free(temp);
}

/* Median-of-three pivot; recurse on the smaller partition to limit stack depth. */
static int median_of_three(int x, int y, int z)
{
    if (x < y) {
        if (y < z) return y;
        return (x < z) ? z : x;
    }
    if (x < z) return x;
    return (y < z) ? z : y;
}

static int partition_array(int a[], int low, int high)
{
    int pivot = median_of_three(a[low], a[low + (high - low) / 2], a[high]);
    int pivot_index = low;
    int i = low - 1, j;

    /* Move the selected pivot value to the final position for Lomuto partitioning. */
    for (j = low; j <= high; j++) {
        if (a[j] == pivot) {
            pivot_index = j;
            break;
        }
    }
    swap_int(&a[pivot_index], &a[high]);

    for (j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            swap_int(&a[i], &a[j]);
        }
    }
    swap_int(&a[i + 1], &a[high]);
    return i + 1;
}

static void quick_sort_recursive(int a[], int low, int high)
{
    while (low < high) {
        int pivot_index = partition_array(a, low, high);
        if (pivot_index - low < high - pivot_index) {
            quick_sort_recursive(a, low, pivot_index - 1);
            low = pivot_index + 1;
        } else {
            quick_sort_recursive(a, pivot_index + 1, high);
            high = pivot_index - 1;
        }
    }
}

void quick_sort(int a[], int n)
{
    if (n > 1) quick_sort_recursive(a, 0, n - 1);
}
