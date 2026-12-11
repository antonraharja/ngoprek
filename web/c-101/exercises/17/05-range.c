// Chapter 17 example: inside and outside a range, and De Morgan's laws.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o range exercises/17/05-range.c
// Run:     ./range

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("A number from 1 to 10: ");
    fgets(line, sizeof line, stdin);
    int x = atoi(line);

    bool inside = x >= 1 && x <= 10;
    bool outside_not = !(x >= 1 && x <= 10);
    bool outside_or = x < 1 || x > 10;

    printf("inside:  %d\n", inside);
    printf("!(x >= 1 && x <= 10): %d\n", outside_not);
    printf("x < 1 || x > 10:      %d\n", outside_or);
    return 0;
}
