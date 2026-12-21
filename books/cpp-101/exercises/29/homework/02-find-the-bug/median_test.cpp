// Homework 29, problem 2: Find the bug. This test passes, but median
// is wrong. Add checks that show it, then fix median.cpp.
#include "check.h"
#include "median.h"

int main() {
    check(median({1, 2, 3}) == 2);
    return failures == 0 ? 0 : 1;
}
