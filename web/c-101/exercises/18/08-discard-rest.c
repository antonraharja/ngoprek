// Chapter 18 example: throw away the rest of a line that was too long
// for the array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o discard exercises/18/08-discard-rest.c
// Run:     ./discard

#include <stdio.h>
#include <string.h>

int main(void) {
    char code[6] = "";
    char name[50] = "";

    printf("Code (up to 5 characters): ");
    fgets(code, sizeof code, stdin);

    size_t end = strcspn(code, "\n");
    if (code[end] == '\n') {
        code[end] = '\0';               // the whole line fit
    } else {
        int c = getchar();              // no newline: the line was cut
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }

    printf("Name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Code [%s], name [%s]\n", code, name);
    return 0;
}
