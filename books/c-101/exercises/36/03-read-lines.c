// Chapter 36 example: read a file line by line. The loop is the one of
// Chapter 18; only the stream changes, from stdin to the opened file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/36/03-read-lines.c
// Run:     ./read-lines

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/poem.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%2d: %s\n", number, line);
    }

    fclose(in);
    printf("%d lines\n", number);
    return 0;
}
