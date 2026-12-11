// Homework 22, problem 1 -- solution.
//
// The count comes from sizeof, so the loop still fits if days are added
// to the list. The day number is the index plus 1.

#include <stdio.h>

int main(void) {
    int steps[7] = {4200, 8100, 6500, 10300, 3900, 12000, 7600};
    size_t count = sizeof(steps) / sizeof(steps[0]);
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Day %zu: %d\n", i + 1, steps[i]);
        total += steps[i];
    }

    printf("Total: %d\n", total);
    printf("Average: %.1f\n", (double) total / count);
    return 0;
}
