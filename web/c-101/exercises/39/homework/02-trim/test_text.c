// Homework 39, problem 2: Find the bug with tests.
//
// text_trim in text.c passes the one test below, and still has a bug.
// Add a check for each edge case: an empty string, a string of only
// spaces, a string with no spaces, one character, one character with
// spaces around it, and spaces inside the text, which must stay. Run
// the tests under AddressSanitizer. When a case crashes or fails, read
// the report, fix text.c, and run again, until every check passes and
// the run is clean.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-text exercises/39/homework/02-trim/test_text.c exercises/39/homework/02-trim/text.c exercises/39/homework/02-trim/check.c
// Run:     ./test-text

#include <string.h>

#include "check.h"
#include "text.h"

static void test_trim(void) {
    char s[20] = "  hi  ";
    text_trim(s);
    CHECK(strcmp(s, "hi") == 0);

    // TODO: one check per edge case.
}

int main(void) {
    test_trim();
    return check_summary();
}
