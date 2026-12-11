// Homework 23, problem 1: Last match.
//
// Write a function
//   int last_index(const int values[], size_t count, int target)
// that returns the index of the LAST element equal to target, or -1
// when there is none. Search from the end, and stop at the first match
// you meet. For the array below the program prints:
//   Last 7 at index 6
//   Last 2 at index 5
//   No 5
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o last-index exercises/23/homework/01-last-index.c
// Run:     ./last-index

#include <stdio.h>

// TODO: write last_index here.

int main(void) {
    int readings[8] = {4, 7, 2, 7, 9, 2, 7, 1};
    size_t count = sizeof(readings) / sizeof(readings[0]);
    int targets[3] = {7, 2, 5};

    for (size_t i = 0; i < 3; i++) {
        // TODO: call last_index(readings, count, targets[i]) and print one
        // of the two kinds of line, in place of this placeholder line:
        printf("TODO: search %zu readings for %d\n", count, targets[i]);
    }
    return 0;
}
