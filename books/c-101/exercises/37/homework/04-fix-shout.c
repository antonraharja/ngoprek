// Homework 37, problem 4: Fix the shout.
//
// shout prints its arguments in upper case, separated by spaces:
//   $ ./shout hello "big world"
//   HELLO BIG WORLD
//   $ ./shout; echo $?
//   usage: ./shout WORD...
//   1
// The usage line goes to stderr. This version compiles without a
// warning, but has four mistakes. Run it with and without arguments,
// with -g -fsanitize=address, and fix them one by one.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o shout exercises/37/homework/04-fix-shout.c
// Run:     ./shout hello "big world"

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
    if (argc < 1) {
        printf("usage: %s WORD...\n", argv[0]);
        return EXIT_SUCCESS;
    }

    for (int i = 0; i <= argc; i++) {
        if (i > 1) {
            putchar(' ');
        }
        print_upper(argv[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
