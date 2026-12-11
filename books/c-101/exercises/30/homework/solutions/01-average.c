// Homework 30, problem 1 -- solution.
//
// The report says: heap-buffer-overflow, READ of size 4 (one int), in
// average_of at line 22, 0 bytes after a 20-byte region (5 ints)
// allocated in main. So the loop reads the int right after the last
// one: it runs while i <= count, one round too many. The fix is i < count.

#include <stdio.h>
#include <stdlib.h>

double average_of(const int *values, size_t count) {
    long long total = 0;
    for (size_t i = 0; i < count; i++) {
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
