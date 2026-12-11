// Homework 25, problem 4: Counter module.
//
// main.c and counter.h are finished. Write the four functions below.
// The module keeps a running total and the number of values added:
//   counter_add(amount)  adds amount to the total and 1 to the count,
//   counter_total()      returns the total,
//   counter_count()      returns how many values were added,
//   counter_reset()      sets both back to 0.
// The two numbers live in variables outside the functions, and only
// this file may see them. The program then prints:
//   total 15, count 3
//   total 0, count 0
//   total 10, count 1
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o counter exercises/25/homework/04-counter/main.c exercises/25/homework/04-counter/counter.c
// Run:     ./counter

#include <stdio.h>

#include "counter.h"

// TODO: the two variables go here.

void counter_add(int amount) {
    // TODO: replace this placeholder line:
    printf("TODO: add %d\n", amount);
}

int counter_total(void) {
    // TODO: replace this placeholder line:
    return 0;
}

int counter_count(void) {
    // TODO: replace this placeholder line:
    return 0;
}

void counter_reset(void) {
    // TODO: replace this placeholder line:
    puts("TODO: reset");
}
