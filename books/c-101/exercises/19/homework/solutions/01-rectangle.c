// Homework 19, problem 1 -- solution.
//
// The outer loop counts rows, the inner loop prints one row of #.
// The newline goes after the inner loop, once per row.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    for (int row = 1; row <= height; row++) {
        for (int col = 1; col <= width; col++) {
            printf("#");
        }
        printf("\n");
    }
    return 0;
}
