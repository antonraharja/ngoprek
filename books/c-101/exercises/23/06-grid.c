// Chapter 23 example: a two-dimensional array, read with nested loops
// and passed to a function with its column count written in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/23/06-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(int points[][4], size_t row) {
    int total = 0;
    for (size_t col = 0; col < 4; col++) {
        total += points[row][col];
    }
    return total;
}

int main(void) {
    // 3 players (rows), 4 rounds (columns)
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    printf("%zu rows, %zu columns\n", rows, cols);
    points[1][2] = 4;           // player 2, round 3

    for (size_t row = 0; row < rows; row++) {
        printf("Player %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf(" %2d", points[row][col]);
        }
        printf("  total %d\n", row_total(points, row));
    }
    return 0;
}
