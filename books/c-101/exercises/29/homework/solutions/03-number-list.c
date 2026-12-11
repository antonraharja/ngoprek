// Homework 29, problem 3 -- solution.
//
// The list starts empty (NULL, count 0, capacity 0). realloc(NULL, size)
// works like malloc, so the first number needs no special case: the
// capacity goes 0 -> 2 -> 4 -> 8. The average needs every number, which
// is why they are kept, and why the list must be able to grow.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 2;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(numbers);
                return 1;
            }
            numbers = bigger;
            capacity = new_capacity;
        }
        numbers[count] = value;
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }

    long long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += numbers[i];
    }
    double average = (double) total / count;

    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Average: %.1f\n", average);
    printf("Above average:");
    for (size_t i = 0; i < count; i++) {
        if (numbers[i] > average) {
            printf(" %d", numbers[i]);
        }
    }
    printf("\n");

    free(numbers);
    return 0;
}
