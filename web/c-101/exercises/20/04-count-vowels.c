// Chapter 20 example: count the characters in a line that match a test.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o vowels exercises/20/04-count-vowels.c
// Run:     ./vowels

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int vowels = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = tolower(line[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            vowels++;
        } else if (c == ' ') {
            spaces++;
        }
    }

    printf("%zu characters, %d vowels, %d spaces\n", strlen(line), vowels, spaces);
    return 0;
}
