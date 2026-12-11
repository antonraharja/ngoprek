// Homework 25, problem 4 -- solution.
//
// The total and the count are declared outside the functions, so they
// keep their values between calls (Chapter 24), and static, so only
// this file can see them. Other files change them only through the four
// functions.

#include "counter.h"

static int total = 0;
static int count = 0;

void counter_add(int amount) {
    total += amount;
    count++;
}

int counter_total(void) {
    return total;
}

int counter_count(void) {
    return count;
}

void counter_reset(void) {
    total = 0;
    count = 0;
}
