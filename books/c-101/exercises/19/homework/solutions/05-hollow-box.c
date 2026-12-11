// Homework 19, challenge -- solution.
//
// Every position gets one character. It is on the border when it is in
// the first or last row, or the first or last column; everything else
// is inside.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Size: ");
    fgets(line, sizeof line, stdin);
    int size = atoi(line);

    for (int row = 1; row <= size; row++) {
        for (int col = 1; col <= size; col++) {
            bool on_border = row == 1 || row == size || col == 1 || col == size;
            if (on_border) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}
