// Chapter 27 example: sort with qsort from <stdlib.h>. qsort calls a
// comparison function that we write and pass to it by name.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort exercises/27/06-qsort.c
// Run:     ./qsort

#include <stdio.h>
#include <stdlib.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_ints(const void *a, const void *b) {
    int x = *(const int *) a;
    int y = *(const int *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int compare_ints_descending(const void *a, const void *b) {
    return compare_ints(b, a);
}

int main(void) {
    int numbers[8] = {29, 10, 14, 37, 13, 5, 37, -4};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints);
    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints_descending);
    print_values(numbers, count);
    return 0;
}
