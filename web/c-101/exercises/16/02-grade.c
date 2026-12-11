// Chapter 16 example: an if / else if / else chain.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grade exercises/16/02-grade.c
// Run:     ./grade

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Score: ");
    fgets(line, sizeof line, stdin);
    int score = atoi(line);

    if (score >= 90) {
        puts("Grade: A");
    } else if (score >= 80) {
        puts("Grade: B");
    } else if (score >= 70) {
        puts("Grade: C");
    } else if (score >= 60) {
        puts("Grade: D");
    } else {
        puts("Grade: F");
    }
    return 0;
}
