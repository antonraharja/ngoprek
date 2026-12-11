// Chapter 12 example: functions from math.h.
// On Linux, -lm at the end of the compile command links the math
// library. MSYS2 does not need it, but it does no harm there.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o mathfn exercises/12/04-math-functions.c -lm
// Run:     .\mathfn.exe

#include <math.h>
#include <stdio.h>

int main(void) {
    printf("sqrt(16)    = %.2f\n", sqrt(16));
    printf("pow(2, 10)  = %.2f\n", pow(2, 10));
    printf("fabs(-4.2)  = %.2f\n", fabs(-4.2));
    printf("round(2.5)  = %.2f\n", round(2.5));
    printf("floor(2.5)  = %.2f\n", floor(2.5));
    printf("ceil(2.5)   = %.2f\n", ceil(2.5));
    printf("round(-2.5) = %.2f\n", round(-2.5));
    printf("floor(-2.5) = %.2f\n", floor(-2.5));
    printf("ceil(-2.5)  = %.2f\n", ceil(-2.5));
    return 0;
}
