// Chapter 27 example: pointer arithmetic counts in elements, not bytes.
// a[i] is the same as *(a + i).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arithmetic exercises/27/02-arithmetic.c
// Run:     ./arithmetic

#include <stdio.h>

int main(void) {
    int numbers[4] = {10, 20, 30, 40};
    double prices[4] = {1.50, 2.25, 0.99, 4.00};

    for (size_t i = 0; i < 4; i++) {
        printf("numbers + %zu = %p, *(numbers + %zu) = %d, numbers[%zu] = %d\n",
               i, (void *) (numbers + i), i, *(numbers + i), i, numbers[i]);
    }
    for (size_t i = 0; i < 4; i++) {
        printf("prices + %zu = %p, *(prices + %zu) = %.2f\n",
               i, (void *) (prices + i), i, *(prices + i));
    }

    int *first = &numbers[0];
    int *last = &numbers[3];
    printf("last - first = %td elements\n", last - first);
    return 0;
}
