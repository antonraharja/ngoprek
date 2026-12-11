// Homework 27, problem 2: Reverse in place.
//
// Write a function
//   void reverse(int *values, size_t count)
// that reverses the caller's array with two pointers: one starts at
// the first element, one at the last. Swap what they point to, move
// them towards each other, and stop when they meet or cross. The
// program prints:
//   1 2 3 4 5 -> 5 4 3 2 1
//   10 20 30 40 -> 40 30 20 10
//   7 -> 7
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse exercises/27/homework/02-reverse.c
// Run:     ./reverse

#include <stdio.h>

void print_values(const int *values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
}

// TODO: write reverse here.

void show(int *values, size_t count) {
    print_values(values, count);
    printf(" -> ");
    // TODO: call reverse.
    print_values(values, count);
    printf("\n");
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[4] = {10, 20, 30, 40};
    int one[1] = {7};

    show(odd, sizeof(odd) / sizeof(odd[0]));
    show(even, sizeof(even) / sizeof(even[0]));
    show(one, sizeof(one) / sizeof(one[0]));
    return 0;
}
