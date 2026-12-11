// Homework 19, problem 4 -- solution.
//
// Both loops used the same i. After the first row the inner loop left
// i at 5, the outer i++ made it 6, and 6 <= 3 was false, so the outer
// loop ended. Each loop needs its own counter.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 4; col++) {
            printf(".");
        }
        printf("\n");
    }
    return 0;
}
