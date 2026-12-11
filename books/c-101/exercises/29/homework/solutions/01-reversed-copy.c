// Homework 29, problem 1 -- solution.
//
// The copy is filled from the other end: element i of the copy is
// element count - 1 - i of the original. The function only reads the
// original, so it takes a const int *. The caller owns the copy.

#include <stdio.h>
#include <stdlib.h>

void print_values(const char *label, const int *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}

// Returns a new array, or NULL. The caller must free it.
int *reversed_copy(const int *values, size_t count) {
    int *copy = malloc(count * sizeof *copy);
    if (copy == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        copy[i] = values[count - 1 - i];
    }
    return copy;
}

int main(void) {
    int digits[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    size_t count = sizeof(digits) / sizeof(digits[0]);

    print_values("Original", digits, count);

    int *reversed = reversed_copy(digits, count);
    if (reversed == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    print_values("Reversed", reversed, count);
    free(reversed);
    return 0;
}
