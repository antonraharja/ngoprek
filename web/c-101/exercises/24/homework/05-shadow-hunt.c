// Homework 24, challenge: Shadow hunt.
//
// This program compiles without a single warning with the usual
// flags, and prints wrong results. It should print:
//   New highest on day 2: 24
//   New highest on day 4: 26
//   Total 156, average 22.3, highest 26
// Compile it with -Wshadow added, use the warnings to find the bugs,
// and fix them, so that it compiles with no warnings even with
// -Wshadow and prints the lines above.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shadow-hunt exercises/24/homework/05-shadow-hunt.c
// Run:     ./shadow-hunt

#include <stdio.h>

int total = 0;

void add_reading(int value) {
    total += value;
}

int main(void) {
    int temps[7] = {21, 24, 19, 26, 23, 18, 25};
    size_t days = sizeof(temps) / sizeof(temps[0]);
    int total = 0;
    int highest = temps[0];

    for (size_t i = 0; i < days; i++) {
        add_reading(temps[i]);
        if (temps[i] > highest) {
            int highest = temps[i];
            printf("New highest on day %zu: %d\n", i + 1, highest);
        }
    }

    printf("Total %d, average %.1f, highest %d\n",
           total, (double) total / days, highest);
    return 0;
}
