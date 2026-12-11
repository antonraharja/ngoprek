// Chapter 18 example: skip the rest of one round with continue.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o continue exercises/18/04-continue.c
// Run:     ./continue

#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0) {
            continue;           // skip multiples of 3
        }
        printf("%d ", i);
    }
    printf("\n");
    return 0;
}
