// Chapter 19 example: a rectangle of stars, one row at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/19/02-grid.c
// Run:     ./grid

#include <stdio.h>

int main(void) {
    const int WIDTH = 6;
    const int HEIGHT = 3;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= WIDTH; col++) {
            printf("*");
        }
        printf("\n");           // end of the row
    }
    return 0;
}
