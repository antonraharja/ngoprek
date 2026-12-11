// Chapter 07 example: printf prints exactly what is in the string.
// It only starts a new line where the string contains \n.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o newlines exercises/07/02-newlines.c
// Run:     .\newlines.exe

#include <stdio.h>

int main(void) {
    // Two calls, one line: the first string has no \n at the end.
    printf("Hello, ");
    printf("world!\n");

    // One call, three lines: each \n starts a new line.
    printf("one\ntwo\nthree\n");

    // \" puts a double quote inside the string.
    printf("She said \"hi\".\n");
    return 0;
}
