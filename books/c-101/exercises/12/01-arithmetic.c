// Chapter 12 example: the arithmetic operators and their order.
// Predict each line before you run the program.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arithmetic exercises/12/01-arithmetic.c
// Run:     .\arithmetic.exe

#include <stdio.h>

int main(void) {
    printf("7 + 2 = %d\n", 7 + 2);
    printf("7 - 2 = %d\n", 7 - 2);
    printf("7 * 2 = %d\n", 7 * 2);
    printf("7 / 2 = %d\n", 7 / 2);          // whole numbers: 3, not 3.5
    printf("7 %% 2 = %d\n", 7 % 2);         // the remainder
    printf("7.0 / 2 = %.2f\n", 7.0 / 2);    // a double in it: 3.50

    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);      // * before +
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);  // brackets first
    printf("10 - 4 - 3 = %d\n", 10 - 4 - 3);    // left to right
    return 0;
}
