// Homework 40, problem 2: Fix the Makefile.
// chart prints a bar chart of four scores between two rulers. The C
// code is finished; the task is in the Makefile.
// Compile: cd exercises/40/homework/02-fix-makefile && make
// Run:     ./chart

#include <stdio.h>
#include <stdlib.h>

#include "bar.h"

#define COUNT 4

static void print_ruler(void) {
    printf("%-8s+", "");
    for (int i = 0; i < BAR_WIDTH; i++) {
        putchar('-');
    }
    printf("+\n");
}

int main(void) {
    const char *names[COUNT] = {"Ani", "Budi", "Citra", "Dewi"};
    const int scores[COUNT] = {85, 40, 100, 65};

    print_ruler();
    for (int i = 0; i < COUNT; i++) {
        bar_print(names[i], scores[i], 100);
    }
    print_ruler();
    return EXIT_SUCCESS;
}
