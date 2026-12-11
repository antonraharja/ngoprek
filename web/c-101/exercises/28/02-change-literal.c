// Chapter 28 example: changing a string literal through a char pointer.
// It compiles without a warning, and the program crashes when it runs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-literal exercises/28/02-change-literal.c
// Run:     ./change-literal

#include <stdio.h>

int main(void) {
    char *name = "keiko";               // should be const char *

    printf("Before: %s\n", name);
    name[0] = 'K';                      // writes into read-only memory
    printf("After:  %s\n", name);
    return 0;
}
