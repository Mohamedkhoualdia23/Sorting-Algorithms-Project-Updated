#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

int *create_random_array(int n, unsigned int seed, int min_value, int max_value);
int *copy_array(const int source[], int n);
void print_array(const int a[], int n);
int is_sorted(const int a[], int n);
void fill_sorted(int a[], int n);
void fill_reverse_sorted(int a[], int n);
void fill_duplicate_data(int a[], int n, unsigned int seed);
int read_int(const char *prompt, int min_value, int max_value, int *value);

#endif
