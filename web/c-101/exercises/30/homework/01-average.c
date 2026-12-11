// Homework 30, problem 1: Read the report.
//
// This program has one memory bug. It compiles without a warning and
// may print a plausible average. Compile and run it with
// AddressSanitizer, and from the report write down:
//   - the kind of error and whether it is a READ or a WRITE, of what size,
//   - the file and line where it happened, and in which function,
//   - the line where the block was allocated, and how large it is.
// Then fix the bug. The fixed program prints:
//   Readings: 18 22 19 25 21
//   Average: 21.0
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o average exercises/30/homework/01-average.c
// Run:     ./average

#include <stdio.h>
#include <stdlib.h>

double average_of(const int *values, size_t count) {
    long long total = 0;
    for (size_t i = 0; i <= count; i++) {
        total += values[i];
    }
    return (double) total / count;
}

int main(void) {
    const int originals[5] = {18, 22, 19, 25, 21};
    size_t count = 5;

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    printf("Readings:");
    for (size_t i = 0; i < count; i++) {
        readings[i] = originals[i];
        printf(" %d", readings[i]);
    }
    printf("\n");

    printf("Average: %.1f\n", average_of(readings, count));
    free(readings);
    return 0;
}
