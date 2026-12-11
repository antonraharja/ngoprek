// Homework 25, problem 4: Counter module. This file is finished; write
// the functions in counter.c.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o counter exercises/25/homework/04-counter/main.c exercises/25/homework/04-counter/counter.c
// Run:     ./counter

#include <stdio.h>

#include "counter.h"

int main(void) {
    counter_add(4);
    counter_add(5);
    counter_add(6);
    printf("total %d, count %d\n", counter_total(), counter_count());

    counter_reset();
    printf("total %d, count %d\n", counter_total(), counter_count());

    counter_add(10);
    printf("total %d, count %d\n", counter_total(), counter_count());
    return 0;
}
