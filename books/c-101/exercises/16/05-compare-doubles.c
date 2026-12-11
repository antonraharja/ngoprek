// Chapter 16 example: comparing doubles with a tolerance.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o doubles exercises/16/05-compare-doubles.c -lm
// Run:     ./doubles

#include <math.h>
#include <stdio.h>

int main(void) {
    const double TOLERANCE = 0.000001;
    double total = 0.1 + 0.2;

    if (total == 0.3) {
        puts("== says: equal");
    } else {
        puts("== says: not equal");
    }

    if (fabs(total - 0.3) < TOLERANCE) {
        puts("tolerance says: equal");
    } else {
        puts("tolerance says: not equal");
    }
    return 0;
}
