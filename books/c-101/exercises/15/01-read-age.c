// Chapter 15 example: read a whole number with scanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-age exercises/15/01-read-age.c
// Run:     .\read-age.exe

#include <stdio.h>

int main(void) {
    int age = 0;

    printf("How old are you? ");
    scanf("%d", &age);

    printf("Next year you will be %d.\n", age + 1);
    return 0;
}
