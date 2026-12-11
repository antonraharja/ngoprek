// Homework 38, problem 4 -- solution.
//
// The check of each line becomes an if: parse_int is called in every
// build, a bad line gets a message with its line number, and a bool
// remembers that something was wrong, for the exit status. The assert
// in letter_grade stays: main only passes scores from 0 to 100, so if
// it ever fires, main has a bug.

#include <assert.h>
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

// Returns the letter grade for a score from 0 to 100.
char letter_grade(int score) {
    assert(score >= 0 && score <= 100);
    if (score >= 90) {
        return 'A';
    }
    if (score >= 80) {
        return 'B';
    }
    if (score >= 70) {
        return 'C';
    }
    if (score >= 60) {
        return 'D';
    }
    return 'F';
}

int main(void) {
    char line[50] = "";
    int line_number = 0;
    bool all_good = true;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\n")] = '\0';
        int score = 0;
        if (!parse_int(line, &score) || score < 0 || score > 100) {
            fprintf(stderr, "grades: line %d: not a score from 0 to 100: [%s]\n",
                    line_number, line);
            all_good = false;
            continue;
        }
        printf("%d %c\n", score, letter_grade(score));
    }

    if (!all_good) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
