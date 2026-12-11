// Chapter 39 example: a test program with no framework. CHECK(cond)
// counts a check and, when cond is false, prints where it is and what it
// says. main returns EXIT_FAILURE if any check failed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o check exercises/39/01-check.c
// Run:     ./check

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The function under test.
bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

// The test runner: two counters, a function that records one check,
// and a macro that calls it with the text and place of the check.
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

static void test_is_leap_year(void) {
    CHECK(is_leap_year(2024));          // divisible by 4
    CHECK(!is_leap_year(2023));         // not divisible by 4
    CHECK(!is_leap_year(1900));         // divisible by 100
    CHECK(!is_leap_year(2100));
    CHECK(is_leap_year(2000));          // divisible by 400
    CHECK(is_leap_year(1600));
}

int main(void) {
    test_is_leap_year();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
