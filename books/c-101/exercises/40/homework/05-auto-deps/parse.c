// Homework 40, problem 5: the parse module from Chapter 39, unchanged.

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "parse.h"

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
