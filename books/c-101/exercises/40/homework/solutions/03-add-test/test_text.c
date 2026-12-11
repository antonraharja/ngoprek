// Homework 40, problem 3 -- solution: test_text.c, unchanged.
// Compile: cd exercises/40/homework/solutions/03-add-test && make test-text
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
