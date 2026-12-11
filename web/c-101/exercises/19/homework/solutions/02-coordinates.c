// Homework 19, problem 2 -- solution.
//
// The inner loop prints the three pairs of one row; the outer loop
// moves to the next row and ends each one with a newline.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 3; col++) {
            printf("(%d,%d) ", row, col);
        }
        printf("\n");
    }
    return 0;
}
