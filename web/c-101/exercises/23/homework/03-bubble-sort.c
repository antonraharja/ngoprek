// Homework 23, problem 3: Bubble sort.
//
// Write a function
//   void bubble_sort(int values[], size_t count)
// that sorts from low to high. One pass walks through the array and
// swaps every neighbour pair that is in the wrong order. Repeat passes
// until a pass makes no swap. Print the array after each pass, using
// print_values. For the array below:
//   Before: 29 10 14 37 13 5
//   Pass 1: 10 14 29 13 5 37
//   Pass 2: 10 14 13 5 29 37
//   Pass 3: 10 13 5 14 29 37
//   Pass 4: 10 5 13 14 29 37
//   Pass 5: 5 10 13 14 29 37
//   Pass 6: 5 10 13 14 29 37
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o bubble-sort exercises/23/homework/03-bubble-sort.c
// Run:     ./bubble-sort

#include <stdbool.h>
#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

// TODO: write bubble_sort here.

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before: ");
    print_values(numbers, count);
    // TODO: call bubble_sort(numbers, count).
    return 0;
}
