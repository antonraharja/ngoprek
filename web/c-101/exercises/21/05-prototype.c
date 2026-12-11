// Chapter 21 example: a prototype lets main come first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o prototype exercises/21/05-prototype.c
// Run:     ./prototype

#include <stdio.h>

int cube(int n);

int main(void) {
    printf("3 cubed is %d\n", cube(3));
    printf("10 cubed is %d\n", cube(10));
    return 0;
}

int cube(int n) {
    return n * n * n;
}
