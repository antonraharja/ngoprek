// Homework 19, problem 3 -- solution.
//
// The inner loop runs up to row, so each row is one number longer.
// The space goes in front of every number except the first.

#include <stdio.h>

int main(void) {
    const int HEIGHT = 5;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= row; col++) {
            if (col > 1) {
                printf(" ");
            }
            printf("%d", col);
        }
        printf("\n");
    }
    return 0;
}
