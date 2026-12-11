// Homework 27, problem 4: Find and change.
//
// Write a function
//   int *find_first(int *values, size_t count, int target)
// that returns a pointer to the first element equal to target, or NULL
// when there is none. Walk with a pointer. In main, use the pointer it
// returns to print the index and to change the element:
//   64 found at index 2
//   100 not found
//   [70, 82, 0, 64, 58, 64]
// (Only the first 64 becomes 0.)
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o find exercises/27/homework/04-find.c
// Run:     ./find

#include <stdio.h>

void print_list(const int *values, size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("]\n");
}

// TODO: write find_first here.

int main(void) {
    int scores[6] = {70, 82, 64, 64, 58, 64};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    // TODO: find 64, print its index and set it to 0.
    // TODO: look for 100 and print that it is not found.
    print_list(scores, count);
    return 0;
}
