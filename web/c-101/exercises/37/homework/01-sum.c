// Homework 37, problem 1: Sum.
//
// Write sum, which adds up the whole numbers given as arguments and
// prints the total:
//   $ ./sum 3 4 5
//   12
//   $ ./sum 10 -2.5 x
//   sum: not a whole number: -2.5
// With no arguments, print a usage line on stderr. Every failure ends
// with EXIT_FAILURE, success with EXIT_SUCCESS. Check with echo $?.
// Use parse_int, and add up in a long long.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/37/homework/01-sum.c
// Run:     ./sum 3 4 5

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

int main(int argc, char *argv[]) {
    // TODO: check argc, convert every argument with parse_int, add them
    // up and print the total.
    (void) argc;
    (void) argv;
    return EXIT_SUCCESS;
}
