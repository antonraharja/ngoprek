// Homework 37, problem 4 -- solution.
//
// The four mistakes:
// 1. argc < 1 is never true: argc counts the program's name, so it is
//    at least 1. "No words" is argc < 2.
// 2. The usage went to stdout with EXIT_SUCCESS. It is an error
//    message, so it goes to stderr, and the status is EXIT_FAILURE.
// 3. The loop started at 0, so the program's own name was printed.
//    The words start at argv[1].
// 4. The loop ran while i <= argc, so its last round read argv[argc],
//    which is NULL; print_upper then read through a NULL pointer, and
//    AddressSanitizer reported a SEGV. The words end at argv[argc - 1].
// With the loop starting at 1, the space goes before every word but
// the first: i > 1.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s WORD...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            putchar(' ');
        }
        print_upper(argv[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
