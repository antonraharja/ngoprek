// Homework 26, problem 3 -- solution.
//
// The return value answers "did it work?"; the two results go out
// through the pointers. The check comes before the division, so the
// program never divides by zero.

#include <stdbool.h>
#include <stdio.h>

bool divide(int dividend, int divisor, int *quotient, int *remainder) {
    if (divisor == 0) {
        return false;
    }
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return true;
}

int main(void) {
    char line[50] = "";
    int dividend = 0;
    int divisor = 0;

    printf("Two numbers: ");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %d", &dividend, &divisor) != 2) {
            puts("Please type two whole numbers.");
        } else {
            int quotient = 0;
            int remainder = 0;
            if (divide(dividend, divisor, &quotient, &remainder)) {
                printf("%d / %d = %d remainder %d\n", dividend, divisor, quotient, remainder);
            } else {
                puts("Cannot divide by zero.");
            }
        }
        printf("Two numbers: ");
    }
    printf("\n");
    return 0;
}
