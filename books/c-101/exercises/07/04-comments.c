// Chapter 07 example: comments.
// A single-line comment starts with two slashes.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o comments exercises/07/04-comments.c
// Run:     .\comments.exe

#include <stdio.h>

int main(void) {
    printf("This line runs.\n"); // This bit of the line is a comment.

    // This is a multi-line note written as several single-line comments.
    // Use // at the start of each line you want to comment out.
    // Useful for long notes or for temporarily disabling code.
    // Chapter 08 shows the other comment form, /* and */.

    printf("This line also runs.\n");
    return 0;
}
