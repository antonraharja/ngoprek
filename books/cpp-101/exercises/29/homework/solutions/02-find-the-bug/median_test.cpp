// Homework 29, problem 2 -- solution: Find the bug.
#include "check.h"
#include "median.h"

int main() {
    check(median({1, 2, 3}) == 2);
    check(median({3, 1, 2}) == 2);     // not sorted
    check(median({4, 1, 3, 2}) == 2.5);  // an even number
    check(median({7}) == 7);
    return failures == 0 ? 0 : 1;
}
