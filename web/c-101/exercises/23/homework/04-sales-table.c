// Homework 23, problem 4: Sales table.
//
// The 2D array below holds the sales of 3 shops (rows) in 4 quarters
// (columns). Print the table with a total at the end of each row, then
// one line with the total of each column and the grand total:
//   Shop 1:   12   15    9   20   56
//   Shop 2:    8   11   14   10   43
//   Shop 3:   17    6   13   18   54
//   Total:    37   32   36   48  153
// Each number is printed with %5d.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sales-table exercises/23/homework/04-sales-table.c
// Run:     ./sales-table

#include <stdio.h>

int main(void) {
    int sales[3][4] = {
        {12, 15, 9, 20},
        {8, 11, 14, 10},
        {17, 6, 13, 18}
    };

    // TODO: nested loops for the rows with their totals, then a loop over
    // the columns for the last line, in place of this placeholder line:
    printf("TODO: first sale %d\n", sales[0][0]);
    return 0;
}
