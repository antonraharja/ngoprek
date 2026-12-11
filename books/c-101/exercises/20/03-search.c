// Chapter 20 example: search a line for the first digit with a found flag.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/20/03-search.c
// Run:     ./search

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isdigit(line[i])) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("First digit: %c at position %zu\n", line[position], position);
    } else {
        puts("No digit in the text.");
    }
    return 0;
}
