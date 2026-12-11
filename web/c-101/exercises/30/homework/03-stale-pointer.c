// Homework 30, problem 3: A pointer into a block that moved.
//
// The program reads numbers into a growable list and keeps a pointer to
// the largest one so far. Without AddressSanitizer it often prints the
// right answer. Run it with AddressSanitizer and type the numbers below.
// Read the "freed by" section: which function freed the block? Then fix
// the program by keeping the index of the largest number (a size_t)
// instead of a pointer to it. For the input 7, 3, 42, 5, 8, 1, 9, 6, 2:
//   9 numbers, capacity 16
//   Largest: 42 (number 3)
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o stale-pointer exercises/30/homework/03-stale-pointer.c
// Run:     ./stale-pointer
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    const int *largest = NULL;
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
        if (largest == NULL || value > *largest) {
            largest = &numbers[count];
        }
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }
    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Largest: %d (number %td)\n", *largest, largest - numbers + 1);
    free(numbers);
    return 0;
}
