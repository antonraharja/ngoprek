// Chapter 11 example: constants with const.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o constants exercises/11/05-constants.c
// Run:     .\constants.exe

#include <stdio.h>

int main(void) {
    const int MAX_LEVEL = 99;
    const double TAX_RATE = 0.11;
    int level = 7;

    printf("Level %d of %d\n", level, MAX_LEVEL);
    printf("Tax rate: %.2f\n", TAX_RATE);

    // Uncomment the next line and compile again to see the error.
    // MAX_LEVEL = 100;
    return 0;
}
