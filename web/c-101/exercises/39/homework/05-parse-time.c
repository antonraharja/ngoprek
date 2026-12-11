// Homework 39, challenge: Test first.
//
// Write bool parse_time(const char *text, int *minutes), test first.
// It accepts a time written HH:MM, exactly five characters, with hours
// from 00 to 23 and minutes from 00 to 59, and stores the minutes since
// midnight in *minutes ("07:30" gives 450). Anything else returns false
// and leaves *minutes unchanged.
//
// parse_time below is a first version that only checks the length.
//   1. Finish test_parse_time first: times that must work ("00:00",
//      "07:30", "23:59") and texts that must not ("24:00", "12:60",
//      "7:30", "07:3", "07-30", "ab:cd", "", "07:30 "), and a check
//      that a failure leaves *minutes unchanged. Run it: the checks
//      show what the first version gets wrong.
//   2. Finish parse_time until every check passes.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o parse-time exercises/39/homework/05-parse-time.c
// Run:     ./parse-time

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int checks_run = 0;
static int checks_failed = 0;

static void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// A first version: it checks only the length. TODO: finish it, after
// the tests.
bool parse_time(const char *text, int *minutes) {
    if (strlen(text) != 5) {
        return false;
    }
    *minutes = 0;
    return true;
}

static void test_parse_time(void) {
    int m = 0;
    CHECK(parse_time("07:30", &m) && m == 450);
    CHECK(!parse_time("24:00", &m));
    // TODO: the other checks.
}

int main(void) {
    test_parse_time();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
