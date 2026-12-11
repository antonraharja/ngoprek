// Chapter 26 example: a function with two results. The lowest and the
// highest value go to the caller's variables through two pointers.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/26/07-min-max.c
// Run:     ./min-max

#include <stdio.h>

// count must be at least 1.
void min_max(const int values[], size_t count, int *min, int *max) {
    *min = values[0];
    *max = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < *min) {
            *min = values[i];
        }
        if (values[i] > *max) {
            *max = values[i];
        }
    }
}

int main(void) {
    int temps[7] = {21, 25, 19, 28, 22, 17, 24};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    int lowest = 0;
    int highest = 0;

    min_max(temps, count, &lowest, &highest);
    printf("Lowest %d, highest %d, range %d\n", lowest, highest, highest - lowest);
    return 0;
}
