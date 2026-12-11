// Homework 40, problem 2 -- solution: bar.c, unchanged.

#include <stdio.h>

#include "bar.h"

void bar_print(const char *label, int value, int max) {
    int length = value * BAR_WIDTH / max;
    printf("%-8s|", label);
    for (int i = 0; i < BAR_WIDTH; i++) {
        if (i < length) {
            putchar('#');
        } else {
            putchar(' ');
        }
    }
    printf("| %d\n", value);
}
