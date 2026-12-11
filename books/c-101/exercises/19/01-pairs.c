// Chapter 19 example: a loop inside a loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pairs exercises/19/01-pairs.c
// Run:     ./pairs

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 2; col++) {
            printf("row %d, col %d\n", row, col);
        }
    }
    return 0;
}
