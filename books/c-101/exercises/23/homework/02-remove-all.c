// Homework 23, problem 2: Remove every match.
//
// Write a function
//   size_t remove_all(int values[], size_t count, int unwanted)
// that removes every element equal to unwanted, keeps the others in
// their order, and returns the new count. Use one pass with two
// indexes: one that reads every element, one that says where the next
// kept element goes. For the list below, removing 0 prints:
//   [3, 0, 5, 0, 0, 8, 1, 0] (8 used)
//   [3, 5, 8, 1] (4 used)
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o remove-all exercises/23/homework/02-remove-all.c
// Run:     ./remove-all

#include <stdio.h>

void print_list(const int values[], size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("] (%zu used)\n", count);
}

// TODO: write remove_all here.

int main(void) {
    int list[10] = {3, 0, 5, 0, 0, 8, 1, 0};
    size_t count = 8;

    print_list(list, count);
    // TODO: count = remove_all(list, count, 0); then print the list again.
    puts("TODO: replace this line");
    return 0;
}
