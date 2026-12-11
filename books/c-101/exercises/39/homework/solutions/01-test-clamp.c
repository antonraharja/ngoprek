// Homework 39, problem 1 -- solution.
//
// One check per kind of input, each with a comment saying which kind.
// The edges are where clamp's two comparisons decide, so a < that
// should be <= (or the other way round) fails exactly there.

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
    CHECK(clamp(-3, 0, 10) == 0);       // below
    CHECK(clamp(42, 0, 10) == 10);      // above
    CHECK(clamp(0, 0, 10) == 0);        // on the lower edge
    CHECK(clamp(10, 0, 10) == 10);      // on the upper edge
    CHECK(clamp(9, 3, 3) == 3);         // low and high the same
    CHECK(clamp(-50, -20, -10) == -20); // negative range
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
