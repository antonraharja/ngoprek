// Chapter 19 example: triangles, where the inner loop depends on the row.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o triangles exercises/19/04-triangles.c
// Run:     ./triangles

#include <stdio.h>

int main(void) {
    const int HEIGHT = 4;

    // Row 1 has 1 star, row 2 has 2, and so on.
    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= row; col++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    // Upside down: the first row has HEIGHT stars.
    for (int row = HEIGHT; row >= 1; row--) {
        for (int col = 1; col <= row; col++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    // Leaning right: spaces first, then stars. Two inner loops.
    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= HEIGHT - row; col++) {
            printf(" ");
        }
        for (int col = 1; col <= row; col++) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
