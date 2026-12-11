// Chapter 37 example: arguments are strings, so a number must be
// converted. atoi gives 0 for text that is not a number and stops
// quietly at the first character that does not fit. parse_int accepts
// only text that is a whole number from start to end, and says so.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o numbers exercises/37/03-numbers.c
// Run:     ./numbers 42 -7 abc 12abc 3.5 " 8 "

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
// (Numbers too large for an int are not caught; Chapter 38 does that.)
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
    for (int i = 1; i < argc; i++) {
        int number = 0;
        printf("%-8s atoi: %3d   parse_int: ", argv[i], atoi(argv[i]));
        if (parse_int(argv[i], &number)) {
            printf("%d\n", number);
        } else {
            printf("not a whole number\n");
        }
    }
    return 0;
}
