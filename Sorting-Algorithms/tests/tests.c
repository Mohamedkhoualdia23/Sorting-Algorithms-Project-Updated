#include "../src/sorting.h"
#include "../src/utils.h"
#include <stdio.h>
#include <stdlib.h>

typedef void (*SortFunction)(int[], int);

int main(void)
{
    SortFunction functions[] = {bubble_sort, selection_sort, insertion_sort,
                                merge_sort, quick_sort};
    const char *names[] = {"Bubble", "Selection", "Insertion", "Merge", "Quick"};
    int original[] = {5, -2, 9, 0, 5, 1, -10, 9};
    int expected[] = {-10, -2, 0, 1, 5, 5, 9, 9};
    int i, j, passed = 0;

    for (i = 0; i < 5; i++) {
        int data[8];
        for (j = 0; j < 8; j++) data[j] = original[j];
        functions[i](data, 8);
        for (j = 0; j < 8; j++) {
            if (data[j] != expected[j]) break;
        }
        if (j == 8) {
            printf("[PASS] %s Sort\n", names[i]);
            passed++;
        } else {
            printf("[FAIL] %s Sort\n", names[i]);
        }
    }
    printf("%d/5 tests passed.\n", passed);
    return passed == 5 ? 0 : 1;
}
