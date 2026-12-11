// Chapter 07 example: puts prints a string and then a new line.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o puts exercises/07/03-puts.c
// Run:     .\puts.exe

#include <stdio.h>

int main(void) {
    puts("Hello, world!");
    puts("puts adds the new line itself.");
    printf("printf needs it written out.\n");
    return 0;
}
