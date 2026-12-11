// Homework 39, problem 2 -- solution: the tests.
//
// Each case gets its own array, because text_trim changes it. The empty
// string and the string of only spaces are the two that found the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-text exercises/39/homework/solutions/02-trim/test_text.c exercises/39/homework/solutions/02-trim/text.c exercises/39/homework/solutions/02-trim/check.c
// Run:     ./test-text

#include <string.h>

#include "check.h"
#include "text.h"

static void test_trim(void) {
    char both[20] = "  hi  ";
    text_trim(both);
    CHECK(strcmp(both, "hi") == 0);

    char empty[20] = "";
    text_trim(empty);
    CHECK(strcmp(empty, "") == 0);

    char spaces[20] = "   ";
    text_trim(spaces);
    CHECK(strcmp(spaces, "") == 0);

    char none[20] = "hello";
    text_trim(none);
    CHECK(strcmp(none, "hello") == 0);

    char one[20] = "x";
    text_trim(one);
    CHECK(strcmp(one, "x") == 0);

    char one_padded[20] = " x ";
    text_trim(one_padded);
    CHECK(strcmp(one_padded, "x") == 0);

    char inside[20] = "  a  b  ";
    text_trim(inside);
    CHECK(strcmp(inside, "a  b") == 0);
}

int main(void) {
    test_trim();
    return check_summary();
}
