// Homework 39, problem 1: Test clamp.
//
// clamp is finished. Write test_clamp with at least seven checks: a
// value inside the range, one below it, one above it, a value on each
// edge, a range where low and high are the same, and a range of
// negative numbers. Run it; every check should pass. Then break clamp
// on purpose (for example, change x < low to x <= low) and see which
// checks catch it.
//   All 7 checks passed.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-clamp exercises/39/homework/01-test-clamp.c
// Run:     ./test-clamp

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns x, or low when x is below low, or high when x is above high.
// low must not be greater than high.
int clamp(int x, int low, int high) {
    if (x < low) {
        return low;
    }
    if (x > high) {
        return high;
    }
    return x;
}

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

static void test_clamp(void) {
    CHECK(clamp(5, 0, 10) == 5);        // inside
    // TODO: the other checks.
}

int main(void) {
    test_clamp();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
