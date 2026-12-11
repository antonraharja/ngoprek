// Homework 21, problem 1 -- solution.
//
// print_row prints the first edge, a loop of width - 2 middle
// characters, the second edge and the newline. main describes the box
// as four rows and leaves the drawing to the function.

#include <stdio.h>

void print_row(char edge, char middle, int width) {
    putchar(edge);
    for (int i = 0; i < width - 2; i++) {
        putchar(middle);
    }
    putchar(edge);
    putchar('\n');
}

int main(void) {
    print_row('+', '-', 10);
    print_row('|', ' ', 10);
    print_row('|', ' ', 10);
    print_row('+', '-', 10);
    return 0;
}
