// Chapter 16 example: the six comparison operators. Each gives 1 or 0.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o compare exercises/16/01-compare.c
// Run:     ./compare

#include <stdio.h>

int main(void) {
    int a = 7;
    int b = 8;

    printf("7 == 7: %d\n", a == 7);
    printf("7 == 8: %d\n", a == b);
    printf("7 != 8: %d\n", a != b);
    printf("7 <  8: %d\n", a < b);
    printf("7 >  8: %d\n", a > b);
    printf("7 <= 7: %d\n", a <= 7);
    printf("7 >= 8: %d\n", a >= b);
    printf("'a' == 'A': %d\n", 'a' == 'A');
    return 0;
}
