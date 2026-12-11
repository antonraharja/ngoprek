// Homework 28, problem 1: Length with pointers.
//
// Write two functions that use a pointer, not an index:
//   size_t text_length(const char *text)
// walks to the '\0' and returns the length by subtracting two pointers.
//   const char *skip_spaces(const char *text)
// returns a pointer to the first character that is not a space (or to
// the '\0' if there is none). Do not use strlen or ctype.h. Output:
//   [hello] length 5
//   [   two words] length 12, without leading spaces: [two words]
//   [    ] length 4, without leading spaces: []
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pointer-length exercises/28/homework/01-pointer-length.c
// Run:     ./pointer-length

#include <stdio.h>

// TODO: write text_length and skip_spaces here.

int main(void) {
    const char *samples[] = {"hello", "   two words", "    "};

    // TODO: print the first sample with its length, and the other two
    // with their length and the text from skip_spaces.
    printf("TODO: %s\n", samples[0]);
    return 0;
}
