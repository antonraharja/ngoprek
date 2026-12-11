// Homework 23, problem 4 -- solution.
//
// Row totals are summed inside the row loop. Column totals need a loop
// over the columns on the outside and the rows on the inside: the same
// two loops, nested the other way round.

#include <stdio.h>

int main(void) {
    int sales[3][4] = {
        {12, 15, 9, 20},
        {8, 11, 14, 10},
        {17, 6, 13, 18}
    };
    size_t rows = sizeof(sales) / sizeof(sales[0]);
    size_t cols = sizeof(sales[0]) / sizeof(sales[0][0]);
    int grand_total = 0;

    for (size_t row = 0; row < rows; row++) {
        int row_total = 0;
        printf("Shop %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf("%5d", sales[row][col]);
            row_total += sales[row][col];
        }
        printf("%5d\n", row_total);
        grand_total += row_total;
    }

    printf("Total: ");
    for (size_t col = 0; col < cols; col++) {
        int col_total = 0;
        for (size_t row = 0; row < rows; row++) {
            col_total += sales[row][col];
        }
        printf("%5d", col_total);
    }
    printf("%5d\n", grand_total);
    return 0;
}
