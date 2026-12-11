// Chapter 27 example: walk through an array with a pointer instead of
// an index. The loop stops when the pointer reaches one past the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/27/04-walk.c
// Run:     ./walk

#include <stdio.h>

void print_values(const int *values, size_t count) {
    const int *end = values + count;
    for (const int *p = values; p < end; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

void add_bonus(int *values, size_t count, int bonus) {
    int *end = values + count;
    for (int *p = values; p < end; p++) {
        *p += bonus;
    }
}

const int *find_highest(const int *values, size_t count) {
    const int *highest = values;
    for (const int *p = values + 1; p < values + count; p++) {
        if (*p > *highest) {
            highest = p;
        }
    }
    return highest;
}

int main(void) {
    int scores[6] = {70, 82, 64, 91, 58, 77};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    print_values(scores, count);
    add_bonus(scores, count, 5);
    print_values(scores, count);

    const int *best = find_highest(scores, count);
    printf("Highest: %d at index %td\n", *best, best - scores);
    return 0;
}
