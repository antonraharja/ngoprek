// Chapter 26 example: swap two of the caller's variables. The first
// version gets copies and changes nothing; the second gets addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o swap exercises/26/03-swap.c
// Run:     ./swap

#include <stdio.h>

void swap_copies(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swap_copies: a = %d, b = %d\n", a, b);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 1;
    int y = 2;

    swap_copies(x, y);
    printf("After swap_copies: x = %d, y = %d\n", x, y);

    swap(&x, &y);
    printf("After swap:        x = %d, y = %d\n", x, y);
    return 0;
}
