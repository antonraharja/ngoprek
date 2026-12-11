// Chapter 36 example: add to the end of a file with mode "a". The
// program counts the lines already in runs.txt (a file that does not
// exist yet has none), then appends one more. Run it several times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/36/06-append.c
// Run:     ./append

#include <stdio.h>

// Returns the number of lines in path; 0 when it cannot be opened.
int count_lines(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return 0;
    }
    int lines = 0;
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        c = fgetc(in);
    }
    fclose(in);
    return lines;
}

int main(void) {
    const char *path = "runs.txt";
    int run = count_lines(path) + 1;

    FILE *out = fopen(path, "a");
    if (out == NULL) {
        perror(path);
        return 1;
    }
    fprintf(out, "Run %d\n", run);
    if (fclose(out) == EOF) {
        perror(path);
        return 1;
    }

    printf("This is run %d.\n", run);
    return 0;
}
