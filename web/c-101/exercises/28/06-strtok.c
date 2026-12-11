// Chapter 28 example: strtok, for recognition. It writes '\0' into the
// line, skips empty fields, and keeps its position in a hidden variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtok exercises/28/06-strtok.c
// Run:     ./strtok

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "Budi,12,,Bandung";     // an array: strtok changes it

    char *field = strtok(line, ",");        // first call: the line
    while (field != NULL) {
        printf("[%s]\n", field);
        field = strtok(NULL, ",");          // later calls: NULL
    }

    printf("Line afterwards: %s\n", line);
    return 0;
}
