// Chapter 39 example: tests for the parse module. It is compiled with
// parse.c and check.c instead of a program's main.c, and uses parse_int
// only through parse.h. The limits assume a 4-byte int, as on Ubuntu.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c
// Run:     ./test-parse

#include <limits.h>

#include "check.h"
#include "parse.h"

static void test_whole_numbers(void) {
    int n = 0;
    CHECK(parse_int("0", &n) && n == 0);
    CHECK(parse_int("42", &n) && n == 42);
    CHECK(parse_int("-17", &n) && n == -17);
    CHECK(parse_int("+5", &n) && n == 5);
    CHECK(parse_int("007", &n) && n == 7);
}

static void test_spaces(void) {
    int n = 0;
    CHECK(parse_int("  8", &n) && n == 8);  // before the number: allowed
    CHECK(!parse_int("8 ", &n));            // after it: not allowed
    CHECK(!parse_int(" ", &n));
}

static void test_not_numbers(void) {
    int n = 0;
    CHECK(!parse_int("", &n));
    CHECK(!parse_int("abc", &n));
    CHECK(!parse_int("-", &n));
    CHECK(!parse_int("12abc", &n));
    CHECK(!parse_int("4.5", &n));
    CHECK(!parse_int("0x1F", &n));
    CHECK(!parse_int("1 2", &n));
    CHECK(!parse_int("12\n", &n));          // the newline must be removed first
}

static void test_limits(void) {
    int n = 0;
    CHECK(parse_int("2147483647", &n) && n == INT_MAX);
    CHECK(parse_int("-2147483648", &n) && n == INT_MIN);
    CHECK(!parse_int("2147483648", &n));    // one more than INT_MAX
    CHECK(!parse_int("-2147483649", &n));   // one less than INT_MIN
    CHECK(!parse_int("99999999999999999999", &n));  // too large for long
}

static void test_failure_leaves_out_alone(void) {
    int n = 123;
    CHECK(!parse_int("abc", &n));
    CHECK(n == 123);
    CHECK(!parse_int("2147483648", &n));
    CHECK(n == 123);
}

int main(void) {
    test_whole_numbers();
    test_spaces();
    test_not_numbers();
    test_limits();
    test_failure_leaves_out_alone();
    return check_summary();
}
