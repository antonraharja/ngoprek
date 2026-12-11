// Homework 38, problem 4: Assert or check?
//
// This program reads one score per line and prints its letter grade.
// It uses assert for everything, and that is wrong twice: a line that
// is not a score from 0 to 100 is bad input, not a mistake in the
// program, and with -DNDEBUG the assert in main disappears together
// with the parse_int call inside it. Run it as it is, then compiled
// with -DNDEBUG, on the input below, and compare.
//
// Then change main: a bad line prints
//   grades: line N: not a score from 0 to 100: [TEXT]
// to stderr, and the program goes on with the next line. At the end it
// returns EXIT_FAILURE if any line was bad. Keep the assert in
// letter_grade: a score outside 0 to 100 there is a mistake in the
// program, since main checks every score first.
//   $ printf '95\n71\nabc\n150\n58\n' | ./grades
//   95 A
//   71 C
//   grades: line 3: not a score from 0 to 100: [abc]
//   grades: line 4: not a score from 0 to 100: [150]
//   58 F
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grades exercises/38/homework/04-grades.c
// Run:     ./grades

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

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        int score = 0;
        // TODO: this is input, not a mistake in the program.
        assert(parse_int(line, &score));
        printf("%d %c\n", score, letter_grade(score));
    }
    return EXIT_SUCCESS;
}
