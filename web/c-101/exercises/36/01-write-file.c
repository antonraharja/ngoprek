// Chapter 36 example: write a file. fopen with "w" creates the file, or
// empties it when it already exists; fputs and fprintf write to it the
// way puts and printf write to the screen; fclose finishes the file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o write-file exercises/36/01-write-file.c
// Run:     ./write-file

#include <stdio.h>

int main(void) {
    const char *names[3] = {"Ana", "Budi", "Keiko"};
    const int scores[3] = {82, 75, 91};

    FILE *out = fopen("scores.txt", "w");
    if (out == NULL) {
        perror("scores.txt");
        return 1;
    }

    fputs("Name   Score\n", out);
    for (size_t i = 0; i < 3; i++) {
        fprintf(out, "%-6s %5d\n", names[i], scores[i]);
    }

    if (fclose(out) == EOF) {
        perror("scores.txt");
        return 1;
    }
    printf("Wrote 3 scores to scores.txt.\n");
    return 0;
}
