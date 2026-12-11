// Chapter 12 example: integer division, mixing int and double, casts.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o division exercises/12/02-division-and-casts.c
// Run:     .\division.exe

#include <stdio.h>

int main(void) {
    int total = 7;
    int count = 2;

    double wrong = total / count;           // int / int: 3, then stored as 3.0
    double right = (double)total / count;   // double / int: 3.5

    printf("wrong: %.2f\n", wrong);
    printf("right: %.2f\n", right);

    int minutes = 135;
    printf("%d minutes = %d h %d min\n", minutes, minutes / 60, minutes % 60);

    double price = 3.99;
    int whole = (int)price;                 // the decimal part is cut off
    printf("(int)%.2f = %d\n", price, whole);
    return 0;
}
