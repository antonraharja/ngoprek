// Homework 22, problem 4 -- solution.
//
// text is not const: the function changes the caller's characters.
// No count is passed, because the loop stops at the '\0'.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

void capitalise(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (i == 0 || text[i - 1] == ' ') {
            text[i] = toupper(text[i]);
        } else {
            text[i] = tolower(text[i]);
        }
    }
}

int main(void) {
    char line[50] = "";

    printf("Name: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    capitalise(line);
    puts(line);
    return 0;
}
