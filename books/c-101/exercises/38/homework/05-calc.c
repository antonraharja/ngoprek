// Homework 38, challenge: A calculator that cannot be fooled.
//
// calc takes a number, an operator and a number as arguments and prints
// the result. The operator is one of + - x / (x, because the shell
// treats * as a file name pattern). Every way it can fail gets its own
// message on stderr and the exit status EXIT_FAILURE:
//   - a number that parse_int does not accept,
//   - an operator that is not one of the four,
//   - division by zero,
//   - a result that does not fit in an int. Compute in long long, where
//     the result of two ints always fits, then check the range.
//   $ ./calc 12 + 30
//   42
//   $ ./calc 6 x 7
//   42
//   $ ./calc 12x + 1
//   calc: not a whole number: 12x
//   $ ./calc 12 % 5
//   calc: unknown operator: %
//   $ ./calc 7 / 0
//   calc: division by zero
//   $ ./calc 2147483647 + 1
//   calc: result does not fit in an int
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calc exercises/38/homework/05-calc.c
// Run:     ./calc 12 + 30

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s NUMBER OP NUMBER (OP is one of + - x /)\n", argv[0]);
        return EXIT_FAILURE;
    }

    int a = 0;
    if (!parse_int(argv[1], &a)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // TODO: parse argv[3] into b, check the operator in argv[2],
    // compute the result in long long, check it, and print it.
    printf("%d\n", a);
    return EXIT_SUCCESS;
}
