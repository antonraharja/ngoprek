// Chapter 21 example: two warnings that only functions can cause.
// This file compiles with warnings on purpose. Read them, run the
// program, then fix both functions.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o two-warnings exercises/21/04-two-warnings.c
// Run:     ./two-warnings

#include <stdio.h>

int sign(int n) {
    if (n > 0) {
        return 1;
    } else if (n < 0) {
        return -1;
    }
}

void greet(int times) {
    puts("Hello!");
}

int main(void) {
    printf("sign(8) = %d\n", sign(8));
    printf("sign(-3) = %d\n", sign(-3));
    printf("sign(0) = %d\n", sign(0));
    greet(3);
    return 0;
}
