// Chapter 38 example: parse_int, a strtol wrapper that accepts a line
// only when all of it is one whole number that fits in an int. The rest
// of the book uses it instead of atoi. Each input line is checked and
// the result printed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parse-int exercises/38/05-parse-int.c
// Run:     ./parse-int
// End the input with Ctrl+D on a new line.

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

int main(void) {
    char line[50] = "";
    int number = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number)) {
            printf("[%s] -> %d\n", line, number);
        } else {
            printf("[%s] -> not a whole number\n", line);
        }
    }
    return 0;
}
