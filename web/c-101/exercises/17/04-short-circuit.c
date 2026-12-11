// Chapter 17 example: && skips its right side when the left is false.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o guard exercises/17/04-short-circuit.c
// Run:     ./guard

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int total = 0;
    int count = 0;

    printf("Total and count: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %d", &total, &count) != 2) {
        puts("Please type two whole numbers, such as 90 3.");
    } else if (count != 0 && total / count > 20) {
        printf("High average: %d\n", total / count);
    } else {
        puts("No high average.");
    }
    return 0;
}
