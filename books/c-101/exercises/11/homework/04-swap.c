// Homework 11, challenge. Swap two variables.
// Exchange the values of left and right, so that the second line
// prints left = 8, right = 3. Do not type the numbers 3 or 8 again:
// use assignments between variables. You may declare one more
// variable.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o swap exercises/11/homework/04-swap.c
// Run:     .\swap.exe

#include <stdio.h>

int main(void) {
    int left = 3;
    int right = 8;

    printf("Before: left = %d, right = %d\n", left, right);

    // TODO: swap the values here.

    printf("After:  left = %d, right = %d\n", left, right);
    return 0;
}
