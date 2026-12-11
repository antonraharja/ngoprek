// Chapter 27 example: a 2D array is an array of rows. Its name becomes
// a pointer to the first row, and the rows lie one after the other.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/27/07-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(const int *row, size_t cols) {
    int total = 0;
    for (size_t col = 0; col < cols; col++) {
        total += row[col];
    }
    return total;
}

int main(void) {
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    for (size_t row = 0; row < rows; row++) {
        printf("Row %zu starts at %p, total %d\n",
               row, (void *) points[row], row_total(points[row], cols));
    }
    printf("sizeof(points[0]): %zu\n", sizeof(points[0]));
    return 0;
}
