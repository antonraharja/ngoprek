// Chapter 21 example: a function with two parameters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/21/02-parameters.c
// Run:     ./parameters

#include <stdio.h>

void print_row(char symbol, int width) {
    for (int i = 0; i < width; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

int main(void) {
    print_row('*', 3);
    print_row('*', 6);
    print_row('=', 12);

    int stars = 4;
    print_row('#', stars * 2);
    return 0;
}
