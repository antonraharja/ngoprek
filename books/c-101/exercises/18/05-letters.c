// Chapter 18 example: go through a string one character at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o letters exercises/18/05-letters.c
// Run:     ./letters

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Stop at the '\0' that ends the string.
    for (size_t i = 0; word[i] != '\0'; i++) {
        printf("%zu: %c\n", i, word[i]);
    }

    // The same positions, with strlen worked out once before the loop.
    size_t length = strlen(word);
    for (size_t i = 0; i < length; i++) {
        word[i] = toupper(word[i]);
    }
    printf("%s\n", word);
    return 0;
}
