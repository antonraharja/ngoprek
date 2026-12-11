// Chapter 20 example: count, accumulate and average in one loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-sum exercises/20/01-count-and-sum.c
// Run:     ./count-sum

#include <stdio.h>

int main(void) {
    int count = 0;
    int total = 0;

    for (int i = 1; i <= 30; i++) {
        if (i % 3 == 0) {
            count++;
            total += i;
        }
    }

    printf("Multiples of 3 from 1 to 30: %d\n", count);
    printf("Their total: %d\n", total);
    if (count > 0) {
        printf("Their average: %.2f\n", (double) total / count);
    }
    return 0;
}
