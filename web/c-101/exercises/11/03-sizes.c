// Chapter 11 example: how many bytes each type takes, with sizeof.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sizes exercises/11/03-sizes.c
// Run:     .\sizes.exe

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 7;

    printf("int:    %zu bytes\n", sizeof(int));
    printf("double: %zu bytes\n", sizeof(double));
    printf("char:   %zu byte\n", sizeof(char));
    printf("bool:   %zu byte\n", sizeof(bool));
    printf("level:  %zu bytes\n", sizeof level);    // a variable works too
    return 0;
}
