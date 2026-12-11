// Homework 15, problem 4 -- solution.
//
// sscanf works like scanf, but reads from a string instead of the
// keyboard. "%d %d" takes two whole numbers separated by spaces.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("Area: %d\n", width * height);
    printf("Perimeter: %d\n", 2 * (width + height));
    return 0;
}
