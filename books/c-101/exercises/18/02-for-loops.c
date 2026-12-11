// Chapter 18 example: for loops that count up, count in steps, and
// count down.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o for-loops exercises/18/02-for-loops.c
// Run:     ./for-loops

#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 5; i++) {
        printf("Push-up %d\n", i);
    }

    for (int i = 0; i <= 100; i += 25) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 10; i > 0; i--) {
        printf("%d ", i);
    }
    printf("\n");
    return 0;
}
