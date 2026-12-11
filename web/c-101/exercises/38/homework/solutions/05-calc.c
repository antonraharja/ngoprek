// Homework 38, challenge -- solution.
//
// Each check comes before the step that needs it: both numbers before
// any arithmetic, the operator before the switch, b before dividing.
// The result is computed in long long, where any sum, difference or
// product of two ints fits, and only then compared with INT_MIN and
// INT_MAX. That also catches INT_MIN / -1, the one division whose
// result does not fit in an int.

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

    int b = 0;
    if (!parse_int(argv[3], &b)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    const char *op = argv[2];
    if (strlen(op) != 1) {
        fprintf(stderr, "calc: unknown operator: %s\n", op);
        return EXIT_FAILURE;
    }

    long long result = 0;
    switch (op[0]) {
        case '+':
            result = (long long) a + b;
            break;
        case '-':
            result = (long long) a - b;
            break;
        case 'x':
            result = (long long) a * b;
            break;
        case '/':
            if (b == 0) {
                fprintf(stderr, "calc: division by zero\n");
                return EXIT_FAILURE;
            }
            result = (long long) a / b;
            break;
        default:
            fprintf(stderr, "calc: unknown operator: %s\n", op);
            return EXIT_FAILURE;
    }

    if (result < INT_MIN || result > INT_MAX) {
        fprintf(stderr, "calc: result does not fit in an int\n");
        return EXIT_FAILURE;
    }
    printf("%lld\n", result);
    return EXIT_SUCCESS;
}
