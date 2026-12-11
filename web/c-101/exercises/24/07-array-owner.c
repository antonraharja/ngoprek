// Chapter 24 example: the caller owns the array, the function fills it.
// A function cannot return an array, and its own local array is gone
// when it returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-owner exercises/24/07-array-owner.c
// Run:     ./array-owner

#include <stdio.h>

void fill_squares(int a[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        int k = i + 1;
        a[i] = k * k;
    }
}

int main(void) {
    int squares[6] = {0};
    size_t count = sizeof(squares) / sizeof(squares[0]);

    fill_squares(squares, count);

    for (size_t i = 0; i < count; i++) {
        printf("%d ", squares[i]);
    }
    printf("\n");
    return 0;
}
