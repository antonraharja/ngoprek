// Chapter 19 example: nested loops over the characters of a string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o staircase exercises/19/06-staircase.c
// Run:     ./staircase

#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Row 0 prints word[0], row 1 prints word[0] and word[1], ...
    for (size_t row = 0; word[row] != '\0'; row++) {
        for (size_t col = 0; col <= row; col++) {
            printf("%c", word[col]);
        }
        printf("\n");
    }
    return 0;
}
