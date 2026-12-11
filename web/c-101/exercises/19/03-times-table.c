// Chapter 19 example: a multiplication table with a header row.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o times exercises/19/03-times-table.c
// Run:     ./times

#include <stdio.h>

int main(void) {
    const int SIZE = 9;

    // Header row: the numbers along the top.
    printf("   |");
    for (int col = 1; col <= SIZE; col++) {
        printf("%4d", col);
    }
    printf("\n");

    // A line under the header: 4 characters + 4 per column.
    for (int i = 0; i < 4 + 4 * SIZE; i++) {
        printf("-");
    }
    printf("\n");

    // One row per number, with the number at the start.
    for (int row = 1; row <= SIZE; row++) {
        printf("%2d |", row);
        for (int col = 1; col <= SIZE; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }
    return 0;
}
