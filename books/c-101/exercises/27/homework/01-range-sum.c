// Homework 27, problem 1: Sum of a range.
//
// Write a function
//   int sum_range(const int *start, const int *end)
// that adds up the elements from start up to, but not including, end.
// Walk with a pointer; do not use an index. Use it to print:
//   Whole week: 35
//   Days 3 to 5: 16
//   Empty range: 0
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o range-sum exercises/27/homework/01-range-sum.c
// Run:     ./range-sum

#include <stdio.h>

// TODO: write sum_range here.

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    // TODO: print the three lines. The whole week runs from week to
    // week + count; days 3 to 5 are week[2] to week[4]; an empty range
    // starts and ends at the same place.
    printf("%zu days\n", count);
    return 0;
}
