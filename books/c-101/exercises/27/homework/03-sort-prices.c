// Homework 27, problem 3: Sort prices.
//
// Write a comparison function
//   int compare_doubles(const void *a, const void *b)
// and sort the prices with qsort, cheapest first. Then print the three
// cheapest and the most expensive price:
//   Sorted: 0.45 0.99 1.20 1.25 2.25 3.80 4.00
//   Cheapest three: 0.45 0.99 1.20
//   Most expensive: 4.00
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-prices exercises/27/homework/03-sort-prices.c
// Run:     ./sort-prices

#include <stdio.h>
#include <stdlib.h>

// TODO: write compare_doubles here.

int main(void) {
    double prices[7] = {2.25, 0.99, 4.00, 1.20, 0.45, 3.80, 1.25};
    size_t count = sizeof(prices) / sizeof(prices[0]);

    // TODO: sort with qsort, then print the three lines.
    printf("%zu prices\n", count);
    return 0;
}
