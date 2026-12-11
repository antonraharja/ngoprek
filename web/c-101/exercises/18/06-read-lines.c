// Chapter 18 example: read lines until the input ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/18/06-read-lines.c
// Run:     ./read-lines
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int number = 0;

    printf("Type some lines. End with Ctrl+D on a new line.\n");

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%d: %s (%zu characters)\n", number, line, strlen(line));
    }

    printf("End of input after %d lines.\n", number);
    return 0;
}
