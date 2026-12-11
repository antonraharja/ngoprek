// Homework 30, problem 3 -- solution.
//
// The "freed by" section points to realloc: when the list grew from 4
// to 8, realloc moved the numbers to a new block and freed the old one,
// and largest still pointed into the old block. An index stays right
// wherever the block is, so the program keeps the position of the
// largest number instead, and reads numbers[largest] when it needs it.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    size_t largest = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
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
        if (count == 0 || value > numbers[largest]) {
            largest = count;
        }
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }
    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Largest: %d (number %zu)\n", numbers[largest], largest + 1);
    free(numbers);
    return 0;
}
