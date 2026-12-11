// Chapter 24 example: each variable exists from its declaration to the
// end of the block it is declared in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o blocks exercises/24/01-blocks.c
// Run:     ./blocks

#include <stdio.h>

int main(void) {
    int total = 0;                      // until the end of main

    for (int i = 1; i <= 3; i++) {      // i: the whole for loop
        int doubled = i * 2;            // doubled: one round of the body
        total += doubled;
        printf("i = %d, doubled = %d, total = %d\n", i, doubled, total);
    }

    if (total > 10) {
        int extra = total - 10;         // extra: this if block only
        printf("%d over ten\n", extra);
    }

    printf("total = %d\n", total);
    return 0;
}
