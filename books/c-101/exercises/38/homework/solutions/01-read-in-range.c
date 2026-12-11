// Homework 38, problem 1 -- solution.
//
// parse_int wants the whole text to be the number, so the newline that
// fgets keeps must be removed first; without that, every line fails.
// The range check stays after the parse, joined with &&, so it only
// looks at number when parse_int put a number there.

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

bool read_in_range(const char *prompt, int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number) && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a whole number from %d to %d: ", low, high);
    }
}

int main(void) {
    int month = 0;
    int day = 0;

    if (!read_in_range("Month (1 to 12): ", 1, 12, &month)) {
        puts("No month given.");
        return EXIT_FAILURE;
    }
    if (!read_in_range("Day (1 to 31): ", 1, 31, &day)) {
        puts("No day given.");
        return EXIT_FAILURE;
    }
    printf("Month %d, day %d\n", month, day);
    return EXIT_SUCCESS;
}
