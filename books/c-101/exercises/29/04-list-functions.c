// Chapter 29 example: the growable list as functions. The list is three
// variables in main; the functions receive their addresses so they can
// change them, including the pointer to the data itself (int **).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o list-functions exercises/29/04-list-functions.c
// Run:     ./list-functions

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(int **data, size_t *count, size_t *capacity, int value) {
    if (*count == *capacity) {
        size_t new_capacity = 4;
        if (*capacity > 0) {
            new_capacity = *capacity * 2;
        }
        int *bigger = realloc(*data, new_capacity * sizeof **data);
        if (bigger == NULL) {
            return false;
        }
        *data = bigger;
        *capacity = new_capacity;
    }
    (*data)[*count] = value;
    (*count)++;
    return true;
}

void list_print(const int *data, size_t count, size_t capacity) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", count, capacity);
}

int main(void) {
    int *squares = NULL;                // empty list: no block yet
    size_t count = 0;
    size_t capacity = 0;

    list_print(squares, count, capacity);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, &count, &capacity, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(squares, count, capacity);
        }
    }

    free(squares);
    return 0;
}
