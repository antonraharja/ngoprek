// Homework 20, problem 2 -- solution.
//
// One loop over the characters, one counter per kind. A character is
// at most one kind, so the tests form one if / else if chain.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int letters = 0;
    int digits = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            letters++;
        } else if (isdigit(line[i])) {
            digits++;
        } else if (line[i] == ' ') {
            spaces++;
        }
    }

    printf("%d letters, %d digits, %d spaces\n", letters, digits, spaces);
    return 0;
}
