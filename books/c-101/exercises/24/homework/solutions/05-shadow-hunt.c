// Homework 24, challenge -- solution.
//
// -Wshadow names two hidden variables:
// 1. main's total hid the global total. add_reading added to the
//    global, and main printed its own total, which stayed 0. The global
//    and add_reading go; main adds to its own total.
// 2. The highest inside the if was a new variable, gone at the closing
//    brace, so main's highest stayed 21 and every day above 21 counted
//    as a new highest. The inner declaration becomes an assignment.

#include <stdio.h>

int main(void) {
    int temps[7] = {21, 24, 19, 26, 23, 18, 25};
    size_t days = sizeof(temps) / sizeof(temps[0]);
    int total = 0;
    int highest = temps[0];

    for (size_t i = 0; i < days; i++) {
        total += temps[i];
        if (temps[i] > highest) {
            highest = temps[i];
            printf("New highest on day %zu: %d\n", i + 1, highest);
        }
    }

    printf("Total %d, average %.1f, highest %d\n",
           total, (double) total / days, highest);
    return 0;
}
