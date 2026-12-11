// Homework 29, problem 1: Reversed copy.
//
// Write
//   int *reversed_copy(const int *values, size_t count)
// that returns a new array from the heap holding the same numbers in
// reverse order, or NULL when malloc fails. The original stays as it
// is. main prints both, then frees the copy. Output:
//   Original: 3 1 4 1 5 9 2 6
//   Reversed: 6 2 9 5 1 4 1 3
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reversed-copy exercises/29/homework/01-reversed-copy.c
// Run:     ./reversed-copy

#include <stdio.h>
#include <stdlib.h>

void print_values(const char *label, const int *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}

// TODO: write reversed_copy here.

int main(void) {
    int digits[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    size_t count = sizeof(digits) / sizeof(digits[0]);

    print_values("Original", digits, count);
    // TODO: make the copy, check it for NULL, print it, free it.
    puts("TODO: replace this line");
    return 0;
}
