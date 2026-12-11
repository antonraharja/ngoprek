// Chapter 28 example: split a line at every comma with strchr, without
// changing the line. Each field is a start pointer and a length.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o split exercises/28/05-split.c
// Run:     ./split

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_fields(const char *line) {
    const char *start = line;
    int number = 1;

    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);     // the last field
        }

        printf("%d: [%.*s]\n", number, (int) length, start);
        number++;

        if (comma == NULL) {
            break;
        }
        start = comma + 1;              // the next field starts after it
    }
}

int main(void) {
    const char *line = "Budi,12,,Bandung";

    print_fields(line);
    printf("Line afterwards: %s\n", line);
    return 0;
}
