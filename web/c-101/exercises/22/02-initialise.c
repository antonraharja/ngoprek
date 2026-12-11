// Chapter 22 example: ways to initialise an array, and counting its elements.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o initialise exercises/22/02-initialise.c
// Run:     ./initialise

#include <stdio.h>

int main(void) {
    int full[4] = {3, 1, 4, 1};
    int partial[4] = {7, 8};                // the rest become 0
    int zeros[4] = {0};                     // every element becomes 0
    double prices[] = {1.50, 2.25, 0.99};   // size taken from the list: 3

    for (size_t i = 0; i < 4; i++) {
        printf("%zu: full %d, partial %d, zeros %d\n", i, full[i], partial[i], zeros[i]);
    }

    size_t count = sizeof(prices) / sizeof(prices[0]);

    printf("sizeof(prices):    %zu\n", sizeof(prices));
    printf("sizeof(prices[0]): %zu\n", sizeof(prices[0]));
    printf("count:             %zu\n", count);

    for (size_t i = 0; i < count; i++) {
        printf("prices[%zu] = %.2f\n", i, prices[i]);
    }
    return 0;
}
